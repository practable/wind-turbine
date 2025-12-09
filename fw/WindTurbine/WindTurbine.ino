/*
Development firmware for Wind Turbine remote lab. 

- Brushless drone motor used as wind driver with speed control.
- Pitot tube pressure difference measurement for wind speed
- Control of blade pitch using a servo
- Control of turbine yaw using a servo
- Measurement of power generation using a brushless DC motor - this is performed using a picoscope and a separate, independent pico stream websocket. May be current sensing here though?

david.reid@ed.ac.uk
27/10/2025
*/

// IMPORT EXTERNAL LIBRARIES
#include "ArduinoJson-v6.9.1.h"
#include <Servo.h>
#include "ms4525do.h"

//JSON serialization
#define COMMAND_SIZE 192  //originally 64 - increased for length of cal data + uuid authorization https://arduinojson.org/v6/assistant
StaticJsonDocument<COMMAND_SIZE> doc;
char command[COMMAND_SIZE];

/*
Control servos
*/
#define YAW_PIN 5
#define PITCH_PIN 6
Servo yawServo;
Servo pitchServo;
const int MAX_SERVO_PULSE_WIDTH = 2300;   //milliseconds
const int MIN_SERVO_PULSE_WIDTH = 700;   //milliseconds

/* 
* An MS4525DO object
*/
bfs::Ms4525do pres;
const float PRESSURE_PA_OFFSET = 164.66;  //pascals, this is the reading from the sensor in still air
const float DENSITY_AIR = 1.20;               //kg/m3
const float K = 1.00;                    //calibration coefficient for the pitot tube

float avg_air_speed = 0;
float current_air_speed = 0;
int avg_count = 0;
const int NUM_AVERAGES = 10;
float air_speeds[NUM_AVERAGES];

// ESC
#define ESC_PIN 9
Servo esc;
#define ESC_MAX_PULSE_WIDTH 2000
#define ESC_MIN_PULSE_WIDTH 1000
#define ESC_UPPER_LIMIT 180
#define ESC_LOWER_LIMIT 0
// #define ESC_ZERO_uS 800
// #define ESC_OPEN_uS 2200
const float BLDC_MOTOR_KV = 400;                 //rpm/V
const float V_MOTOR_SUPPLY = 24.0;
//float escSignal;

//timing
unsigned long previousControlTime = 0;
const unsigned long controlTimeInterval = 10; //millis
unsigned long previousReportTime = 0;
const unsigned long reportTimeInterval = 500; //millis
unsigned long previousReadTime = 0;
const unsigned long readTimeInterval = 100; //millis
unsigned long startBumpTime = 0;
const unsigned long bumpTimeInterval = 500; //millis

// update flags
bool shouldYawUpdate = false;
bool shouldPitchUpdate = false;
bool shouldSpeedUpdate = false;
bool shouldBump = false;

//variable values - these are all raw servo values between 0 - 180 for zero to max duty cycle 
float currentYaw = 0;               //between 0 - 120 hardware limit
float currentPitch = 0;             // between 0 - 32 hardware limit
float currentSpeed = 0;             // between 0 - 180 (but with a soft limit of 80 set)

//set values
float setYaw = 0;
float setPitch = 0;
float setSpeed = 0;

//max values
//all based on the use of servo library with a write function expects 0 - 180. The pulse width equivalent for 0 and 180 are set when servo.attach is run
const float MAX_YAW = 120;
const float MAX_PITCH = 32;
const float MAX_SPEED = 80;

//min values
const float MIN_YAW = 0;
const float MIN_PITCH = 0;
const float MIN_SPEED = 0;

//bump speed setting
const float BUMP = 80;

//scaling factors for speeding up or slowing down the updates of hardware
// const float YAW_SCALE_FACTOR = 1;
// const float PITCH_SCALE_FACTOR = 1;
// const float SPEED_SCALE_FACTOR = 1;

//voltage measurement
#define VOLTAGE_PIN A0
const float V_REF = 5;    //logic voltage of nano every, analogRead values between 0 - 1023 at 10bit resolution, 0 - 4095 for 12 bit
const float R_BITS = 10.0;  
const float ADC_STEPS = (1 << int(R_BITS)) - 1;   //number of analogRead steps equal to 2^R_BITS - 1
const int NUM_SAMPLES = 200;
const int SAMPLING_PERIOD = 100;                  //microseconds
float voltages[NUM_SAMPLES];                      //the sampled voltages as an array
//float times[NUM_SAMPLES];                      // times when sampled voltages taaken
float Vrms = 0.00;
float Vpeak = 0.00;
float Vavg = 0.00;                                
//const float V_DIODE_FORWARD = 0.5;                //voltage drop across 1 diode in half bridge rectifier
const float GENERATOR_KV = 13600;                 //rpm/V, TEMP VALUE FOR THE TEST MOTOR - UPDATED FOR LATEST MOTOR BUT NOT ABSOLUTELY VALIDATED
const float AMPLIFIER_GAIN = 6.0;               // gain of the op-amp, SPECIFIED BY ELECTRONICS
//const float V_NOISE_RANGE = 0.02;                 // value below which is considered electrical noise only and the measured V is still 0
//const float V_PEAK_MIN = 0.05;                     //small peaks may be present in the noise background when measuring 0 volts, these need to be ignored

// led indicators
#define LED_LOW_PIN 10
#define LED_MED_PIN 11
#define LED_HIGH_PIN 12
const float LED_LOW_VAL = 0.05;
const float LED_MED_VAL = 0.1;
const float LED_HIGH_VAL = 0.2;

// switching load state
// for controlling the transistor to switch on/off the small load resistor R
// NOT IMPLEMENTED IN ELECTRONICS YET
#define LOAD_SWITCH 8
bool shouldSwitchLoad = false;
bool switchLoadTo = false;    //true -> small R connected into circuit, false -> small R disconnected, only large R left.

//FAN TIMEOUT VARIABLES
const float FAN_TIMEOUT = 300000;   //5 minute timeout on BLDC motor if command not received
float FAN_TIMEOUT_START = 0;         // initialise the fan timeout current time to 0 but update in setup
bool FAN_TIMEOUT_FLAG = false;        //has the fan timed out

//CUT-IN FAN AND GENERATOR VARIABLES
// these could both be temporary until better electrical measures of actual movement are available e.g. via pulse counting
const int BLDC_MOTOR_CUTIN = 6;       //as a raw ESC/PWM signal
const float GENERATOR_RPM_CUTIN = 100.0;  //in rpm, the min speed that the calculated rpm must be before actually reporting that value instead of 0.

/**
 * Defines the valid states for the state machine
 * 
 */
typedef enum
{
  STATE_STANDBY = 0,        
  STATE_SETUP = 1,           //perform one-off setup tasks that only run on a power cycle
  STATE_CONTROLLER = 2,       //core state that runs the experiment, each other state returns to this one each loop.
  STATE_READ_WIND_SPEED = 3,
  STATE_UPDATE_MOTOR_SPEED = 4,
  STATE_UPDATE_YAW = 5,
  STATE_UPDATE_PITCH = 6,
  STATE_STOP = 7,
  STATE_BUMP = 8,            //large increase in wind speed to get turbine moving
  STATE_SAMPLE_VOLTAGE = 9,            //blocking state that collects a sample of analog voltage measurements
  STATE_SET_INDICATORS = 10,
  STATE_SWITCH_LOAD = 11          //NOT IMPLEMENTED
  
} StateType;

//state Machine function prototypes
//these are the functions that run whilst in each respective state.
void Sm_State_Standby(void);
void Sm_State_Setup(void);
void Sm_State_Controller(void);
void Sm_State_Read_Wind_Speed(void);
void Sm_State_Update_Motor_Speed(void);
void Sm_State_Update_Yaw(void);
void Sm_State_Update_Pitch(void);
void Sm_State_Stop(void);
void Sm_State_Bump(void);
void Sm_State_Sample_Voltage(void);
void Sm_State_Set_Indicators(void);
void Sm_State_Switch_Load(void);


StateType readSerialJSON(StateType); //has to come after type definition

/**
 * Type definition used to define the state
 */
 
typedef struct
{
  StateType State; /**< Defines the command */
  void (*func)(void); /**< Defines the function to run */
} StateMachineType;

/**
 * A table that defines the valid states of the state machine and
 * the function that should be executed for each state
 */
StateMachineType StateMachine[] =
{
  {STATE_STANDBY, Sm_State_Standby},
  {STATE_SETUP, Sm_State_Setup},
  {STATE_CONTROLLER, Sm_State_Controller},
  {STATE_READ_WIND_SPEED, Sm_State_Read_Wind_Speed},
  {STATE_UPDATE_MOTOR_SPEED, Sm_State_Update_Motor_Speed},
  {STATE_UPDATE_YAW, Sm_State_Update_Yaw},
  {STATE_UPDATE_PITCH, Sm_State_Update_Pitch},
  {STATE_STOP, Sm_State_Stop},
  {STATE_BUMP, Sm_State_Bump},
  {STATE_SAMPLE_VOLTAGE, Sm_State_Sample_Voltage},
  {STATE_SET_INDICATORS, Sm_State_Set_Indicators},
  {STATE_SWITCH_LOAD, Sm_State_Switch_Load},

};
 
int NUM_STATES = 12;

/**
 * Stores the current state of the state machine
 */
 
StateType SmState = STATE_SETUP;


//DEFINE STATE MACHINE FUNCTIONS================================================================

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ STATE_STANDBY ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//TRANSITION: STATE_STANDBY -> STATE_STANDBY
void Sm_State_Standby(void){
  
  SmState = STATE_STANDBY;
  
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ STATE_SETUP ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//TRANSITION: STATE_SETUP -> STATE_CONTROLLER
// void Sm_State_Setup(void){

//   for (int i=0; i<NUM_AVERAGES;i++){
//     air_speeds[i] = 0.0;
//   }

//   pinMode(ESC_PIN, OUTPUT);
//   pinMode(POT_PIN, INPUT);
//   esc.attach(ESC_PIN, ESC_MIN_PULSE_WIDTH, ESC_MAX_PULSE_WIDTH);
//   esc.write(0);
//   delay(1000);

//   Serial.begin(115200);
//   while(!Serial);
//   Wire.begin();
//   Wire.setClock(400000);
//   /* 
//   * I2C address of 0x28, on bus 0, with a -1 to +1 PSI range
//   */
//   pres.Config(&Wire, 0x28, 1.0f, -1.0f);
//   /* Starting communication with the pressure transducer */
//   if (!pres.Begin()) {
//     Serial.println("Error communicating with sensor");
//     while(1){}
//   }
  
//    SmState = STATE_CONTROLLER;
  
// }

void Sm_State_Setup(void){

  pinMode(ESC_PIN, OUTPUT);
  esc.attach(ESC_PIN, ESC_MIN_PULSE_WIDTH, ESC_MAX_PULSE_WIDTH);
  esc.write(0);

  pinMode(LOAD_SWITCH, OUTPUT);
  digitalWrite(LOAD_SWITCH, LOW);

  yawServo.attach(YAW_PIN, MIN_SERVO_PULSE_WIDTH, MAX_SERVO_PULSE_WIDTH);
  pitchServo.attach(PITCH_PIN, MIN_SERVO_PULSE_WIDTH, MAX_SERVO_PULSE_WIDTH);

  yawServo.write(0);
  pitchServo.write(0);

  delay(100);   //time for servos to reset to 0

  Serial.begin(115200);
  while(!Serial);

//setup for voltage measurements
  for (int i=0; i<NUM_SAMPLES;i++){
    voltages[i] = 0.0;
    //times[i] = 0.0;
  }

//setup for pitot tube
  for (int i=0; i<NUM_AVERAGES;i++){
    air_speeds[i] = 0.0;
  }

  /*
  IN DEVELOPMENT WHERE PITOT TUBE IS NOT CONNECTED THEN COMMENT OUT BETWEEN HERE =====
  */

  Wire.begin();
  Wire.setClock(400000);
  /* 
  * I2C address of 0x28, on bus 0, with a -1 to +1 PSI range
  */
  pres.Config(&Wire, 0x28, 1.0f, -1.0f);
  /* Starting communication with the pressure transducer */
  if (!pres.Begin()) {
    Serial.println("{\"error\":\"cannot read from pitot tube\"}");
  }

  /*
  ===== AND HERE
  */

  FAN_TIMEOUT_START = millis();   //so that the timeout does not trigger straight away
  
   SmState = STATE_CONTROLLER;
  
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ STATE_STOP ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//TRANSITION: STATE_STOP -> STATE_CONTROLLER
void Sm_State_Stop(void){

  //set all flags to appropriate values
  shouldYawUpdate = false;      //want the yaw to stop where it is
  shouldPitchUpdate = false;    //want the pitch to stop where it is
  shouldSpeedUpdate = true;     //want the motor to slow to a stop

  //stop motor speed
  setSpeed = 0;

  //set all other set to values to their current value
  setYaw = currentYaw;        // stops them moving if the update flag changed
  setPitch = currentPitch;    // stops them moving if the update flag changed
  

  SmState = STATE_CONTROLLER;
  
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ STATE_CONTROLLER ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//TRANSITION: STATE_CONTROLLER -> STATE_CONTROLLER
void Sm_State_Controller(void){

  //UPDATING SIGNALS TO CONTROL HARDWARE HAPPENS ON AN INTERVAL
  if(millis() - previousControlTime >= controlTimeInterval){
    
    if(shouldSpeedUpdate && !shouldBump){
      Sm_State_Update_Motor_Speed();
    }

    if(shouldPitchUpdate){
      Sm_State_Update_Pitch();
    }

    if(shouldYawUpdate){
      Sm_State_Update_Yaw();
    }

    if(shouldBump){
      Sm_State_Bump();
    }

    if(shouldSwitchLoad){
      Sm_State_Switch_Load();
      shouldSwitchLoad = false;
    }

    previousControlTime = millis();
  }

  //READING HARDWARE HAPPENS ON AN INTERVAL
  if(millis() - previousReadTime >= readTimeInterval){
    
    Sm_State_Read_Wind_Speed();
    Sm_State_Sample_Voltage();    //still testing the output from this
    previousReadTime = millis();
    
  }

  //REPORTING HAPPENS ON AN INTERVAL (DIFFERENT FROM READING AND CONTROLLING HARDWARE)
  if(millis() - previousReportTime >= reportTimeInterval){

    //first, calculate appropriate voltage values from the sampled voltage data and set global variables that will be reported
    //Vrms = RMS(voltages, NUM_SAMPLES);
    //float Vmax = Maximum(voltages, NUM_SAMPLES);    //get measured maximum voltage
    // float Vmax = GetAveragePeak(voltages, NUM_SAMPLES); //rather than using the absolute max voltage measured, find an average of the peaks as they periodically fluctuate over a rotation
    // if(Vmax > V_NOISE_RANGE){
    //   Vpeak = Vmax + V_DIODE_FORWARD;               //total generated voltage, including the drop across diodes
    // } else{
    //   Vpeak = 0.00;                                 // else we are not outside the noise range so set Vpeak to 0.
    // }

    Vavg = Average(voltages, NUM_SAMPLES);
    

    //then report
    report();
    Sm_State_Set_Indicators();    //still testing this
    previousReportTime = millis();
    
  }


  //check whether the FAN TIMEOUT has triggered and stop the fan if so
  if(!FAN_TIMEOUT_FLAG && (millis() - FAN_TIMEOUT_START >= FAN_TIMEOUT)){
    SmState = STATE_STOP;
    FAN_TIMEOUT_FLAG = true;
  } else{
    SmState = STATE_CONTROLLER;
  }
  
   
  
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ STATE_READ_WIND_SPEED ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//TRANSITION: STATE_SETUP -> STATE_CONTROLLER
void Sm_State_Read_Wind_Speed(void){

    if (pres.Read()) {
        //Serial.println(pres.pres_pa());
        float airspeed = ConvertToAirSpeed(pres.pres_pa() + PRESSURE_PA_OFFSET);

        current_air_speed = airspeed;
        avg_air_speed = MovingAverage(airspeed);

        
    }

   SmState = STATE_CONTROLLER;
  
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ STATE_UPDATE_MOTOR_SPEED ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//TRANSITION: STATE_UPDATE_MOTOR_SPEED -> STATE_CONTROLLER
void Sm_State_Update_Motor_Speed(void){

  //escSignal = map(setSpeed, MIN_SPEED, MAX_SPEED, ESC_LOWER_LIMIT, ESC_UPPER_LIMIT);
  if(currentSpeed > setSpeed){
    currentSpeed -= 1;
    esc.write(currentSpeed);
    shouldSpeedUpdate = true;
  } 
  else if(currentSpeed < setSpeed){
    currentSpeed += 1;
    esc.write(currentSpeed);
    shouldSpeedUpdate = true;
  } 
  else {
    shouldSpeedUpdate = false;
  }
  
   SmState = STATE_CONTROLLER;
  
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ STATE_UPDATE_YAW ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//TRANSITION: STATE_UPDATE_YAW -> STATE_CONTROLLER
void Sm_State_Update_Yaw(void){

  if(currentYaw > setYaw){
    currentYaw -= 1;
    yawServo.write(currentYaw);
    shouldYawUpdate = true;
  } 
  else if(currentYaw < setYaw){
    currentYaw += 1;
    yawServo.write(currentYaw);
    shouldYawUpdate = true;
  } 
  else {
    shouldYawUpdate = false;
  }
  
   SmState = STATE_CONTROLLER;
  
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ STATE_UPDATE_PITCH ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//TRANSITION: STATE_UPDATE_PITCH -> STATE_CONTROLLER
void Sm_State_Update_Pitch(void){

  if(currentPitch > setPitch){
    currentPitch -= 1;
    pitchServo.write(currentPitch);
    shouldPitchUpdate = true;
  } 
  else if(currentPitch < setPitch){
    currentPitch += 1;
    pitchServo.write(currentPitch);
    shouldPitchUpdate = true;
  } 
  else {
    shouldPitchUpdate = false;
  }
  
   SmState = STATE_CONTROLLER;
  
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ STATE_BUMP ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//TRANSITION: STATE_BUMP -> STATE_BUMP -> STATE_CONTROLLER
void Sm_State_Bump(void){
  // increase motor speed to large value for short time and then return to set motor speed
  if(millis() - startBumpTime >= bumpTimeInterval){
    
    shouldBump = false;
    shouldSpeedUpdate = true;
    
  } 
  else
  {
    esc.write(BUMP);
    currentSpeed = BUMP;  // so that when we leave bump state currentSpeed is not equal to setSpeed and motor will slow.
    shouldBump = true;
  }

  SmState = STATE_CONTROLLER;

}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ STATE_SAMPLE_VOLTAGE ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//TRANSITION: STATE_SAMPLE_VOLTAGE -> STATE_CONTROLLER
void Sm_State_Sample_Voltage(void){

  for(int i = 0; i < NUM_SAMPLES; i++){

    voltages[i] = (analogRead(VOLTAGE_PIN) / ADC_STEPS) * V_REF;
    //times[i] = micros();
    delayMicroseconds(SAMPLING_PERIOD);   //although this sampling period delay is set, each sample typically takes longer approx 260us

  }

   SmState = STATE_CONTROLLER;
  
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ STATE_SET_INDICATORS ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//TRANSITION: STATE_SET_INDICATORS -> STATE_CONTROLLER
void Sm_State_Set_Indicators(void){

  if(Vavg >= LED_LOW_VAL){
    digitalWrite(LED_LOW_PIN, HIGH);
  } else {
    digitalWrite(LED_LOW_PIN, LOW);
  }

  if(Vavg >= LED_MED_VAL){
    digitalWrite(LED_MED_PIN, HIGH);
  } else {
    digitalWrite(LED_MED_PIN, LOW);
  }

  if(Vavg >= LED_HIGH_VAL){
    digitalWrite(LED_HIGH_PIN, HIGH);
  } else {
    digitalWrite(LED_HIGH_PIN, LOW);
  }
  
   SmState = STATE_CONTROLLER;
  
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ STATE_SWITCH_LOAD ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//TRANSITION: STATE_SWITCH_LOAD -> STATE_CONTROLLER
void Sm_State_Switch_Load(void){

  if(switchLoadTo){
    digitalWrite(LOAD_SWITCH, HIGH);
  } else{
    digitalWrite(LOAD_SWITCH, LOW);
  }

   SmState = STATE_CONTROLLER;
  
}




//STATE MACHINE RUN FUNCTION
void Sm_Run(void)
{
  if (SmState < NUM_STATES)
  {
    SmState = readSerialJSON(SmState);      
    (*StateMachine[SmState].func)();        //reads the current state and then runs the associated function
    
  }
  else{
    Serial.println("Exception in State Machine");
  }
  
}



void setup() {

  SmState = STATE_SETUP;
  Sm_Run();

}

void loop() {

  Sm_Run();

}


StateType readSerialJSON(StateType SmState){
  if(Serial.available() > 0)
  {
    Serial.readBytesUntil(10, command, COMMAND_SIZE);
    deserializeJson(doc, command);
    
    const char* set = doc["set"];
    
    if(strcmp(set, "yaw")==0)
    {
        float new_yaw = doc["to"];

        FAN_TIMEOUT_START = millis();   //could shift to on any command received, but keeping in only the appropriate commands for now
        FAN_TIMEOUT_FLAG = false;
        
        if(new_yaw >= MIN_YAW && new_yaw <= MAX_YAW)
        {
          setYaw = new_yaw;
          shouldYawUpdate = true;
        } 
        else
        {
          Serial.println("{\"error\":\"outside position range for yaw\"}");
        }
  } 
  else if(strcmp(set, "pitch")==0)
    {
        float new_pitch = doc["to"];

        FAN_TIMEOUT_START = millis();   //could shift to on any command received, but keeping in only the appropriate commands for now
        FAN_TIMEOUT_FLAG = false;
        
        if(new_pitch >= MIN_PITCH && new_pitch <= MAX_PITCH)
        {
          setPitch = new_pitch;
          shouldPitchUpdate = true;
        } 
        else
        {
          Serial.println("{\"error\":\"outside position range for pitch\"}");
        }
  } 
  else if(strcmp(set, "speed")==0)
    {
        float new_speed = doc["to"];

        FAN_TIMEOUT_START = millis();   //could shift to on any command received, but keeping in only the appropriate commands for now
        FAN_TIMEOUT_FLAG = false;
        
        if(new_speed >= MIN_SPEED && new_speed <= MAX_SPEED)
        {
          setSpeed = new_speed;
          shouldSpeedUpdate = true;
        } 
        else
        {
          Serial.println("{\"error\":\"outside speed range for motor\"}");
        }
  } 
  else if(strcmp(set, "load")==0)
    {
        bool new_load = doc["to"];
        
        switchLoadTo = new_load;
        shouldSwitchLoad = true;
  } 
  else if(strcmp(set, "bump")==0)
    {
        shouldBump = true;
        startBumpTime = millis();
        
    } 
    else if(strcmp(set, "state")==0)
    {
      
      const char* new_state = doc["to"];

        if(strcmp(new_state, "standby") == 0)
        {
          SmState = STATE_STANDBY;
        } 
        else if(strcmp(new_state, "start") == 0)
        {
          SmState = STATE_CONTROLLER;
        }
        else if(strcmp(new_state, "setup") == 0)
        {
          SmState = STATE_SETUP;
        }
        else if(strcmp(new_state, "stop") == 0)
        {
          SmState = STATE_STOP;
        }
    }  
  }
      return SmState;     //return whatever state it changed to or maintain the state.
 } 

// void report(){
//   Serial.print("{\"t\":");
//   Serial.print(millis());
//   Serial.print(",\"voltages\":");
//   for (int i=0; i<NUM_SAMPLES;i++){
//     Serial.print(voltages[i]);
//     Serial.print(",");
//   }

//   Serial.print(",\"times\":");
//   for (int i=0; i<NUM_SAMPLES;i++){
//     Serial.print(times[i]);
//     Serial.print(",");
//   }

//   Serial.print(",\"voltage_rms\":");
//   Serial.print(Vrms);                            //Vpeak has been set globally before this report
//   Serial.print(",\"voltage_peak\":");
//   Serial.print(Vpeak);                            //Vpeak has been set globally before this report
//   Serial.print(",\"generator_rpm\":");
//   Serial.print(CalculateRPMFromVoltage(Vpeak));   //Vpeak has been set globally before this report
//   Serial.print(",\"motor_rpm\":");
//   Serial.print(CalculateRPMFromESC(currentSpeed));

//     Serial.println("}");
// }

void report(){

  Serial.print("{\"t\":");
  Serial.print(millis());
  Serial.print(",\"speed\":");
  Serial.print(currentSpeed);
  Serial.print(",\"pitch\":");
  Serial.print(currentPitch);
  Serial.print(",\"yaw\":");
  Serial.print(currentYaw);
  Serial.print(",\"speedUpdating\":");
  Serial.print(shouldSpeedUpdate);
  Serial.print(",\"pitchUpdating\":");
  Serial.print(shouldPitchUpdate);
  Serial.print(",\"yawUpdating\":");
  Serial.print(shouldYawUpdate);
  Serial.print(",\"loadOn\":");
  Serial.print(switchLoadTo);
  Serial.print(",\"airspeed\":");
  Serial.print(current_air_speed);
  Serial.print(",\"avgAirspeed\":");
  Serial.print(avg_air_speed);
  // Serial.print(",\"voltage_rms\":");
  // Serial.print(Vrms);                            //Vpeak has been set globally before this report
  Serial.print(",\"voltage_peak\":");
  Serial.print(Vpeak);                            //Vpeak has been set globally before this report
  Serial.print(",\"voltage_avg\":");
  Serial.print(Vavg/AMPLIFIER_GAIN);                            //Vpeak has been set globally before this report
  Serial.print(",\"generator_rpm\":");
  Serial.print(CalculateRPMFromVoltage(Vavg/AMPLIFIER_GAIN));   //Vpeak has been set globally before this report
  Serial.print(",\"motor_rpm\":");
  Serial.print(CalculateRPMFromESC(currentSpeed));
  Serial.print(",\"timeout_flag\":");
  Serial.print(FAN_TIMEOUT_FLAG);


  Serial.println("}");
}

// Helper functions

float CalculateRPMFromVoltage(float voltage){
  float rpm = GENERATOR_KV*voltage;
  if(rpm < GENERATOR_RPM_CUTIN){
    return 0.0;
  } else{
    return rpm;
  }
  
}

float CalculateRPMFromESC(float escsignal){
  if(escsignal < BLDC_MOTOR_CUTIN){
    return 0.0;
  } else{
    return BLDC_MOTOR_KV * (escsignal/ESC_UPPER_LIMIT) * V_MOTOR_SUPPLY;
  }
 
}

float ConvertToAirSpeed(float pa_diff){
  return K * sqrt(2*abs(pa_diff)/DENSITY_AIR);
}

// Currently unused
float RunningAverage(float airspeed){
  float r_avg = (avg_air_speed*avg_count + 5*airspeed) / (avg_count + 5);
  if(avg_count >= 1000){
    avg_count = 0;
    avg_air_speed = 0;
  }
  avg_count += 5;

  return r_avg;
}


float Mean(float values[]){
  float sum = 0;
  for (int i=0; i<NUM_AVERAGES;i++){
    sum += values[i];
  }

  return sum/NUM_AVERAGES;
}

float MovingAverage(float airspeed){
  air_speeds[avg_count % NUM_AVERAGES] = airspeed;
  float r_avg = Mean(air_speeds);

  avg_count += 1;

  if(avg_count == 50){
    avg_count = 0;
  }

  return r_avg;
}

float RMS(float values[], int length){
  float rms = 0.00;
  for (int i=0; i<length;i++){
    rms += (values[i] * values[i]);
  }

  rms = rms / length;

  return rms;
}

float Maximum(float values[], int length){
  float max_value = 0;
  for (int i=0; i<length;i++){
    max_value = max(values[i], max_value);
  }

  return max_value;
}

float Average(float values[], int length){
  float sum = 0;
  for (int i=0; i<length;i++){
    sum += values[i];
  }

  return sum/length;
}

// float GetAveragePeak(float values[], int length){
//   float max_value = 0;
//   float min_value = INFINITY;
//   //the first and final values in the array cannot be checked as peaks, so leave them out
//   for (int i=1; i<length-1;i++){
//     //a value is a peak if the values either side of it are smaller
//     if(values[i-1] <= values[i] && values[i+1] <= values[i]){
//       //if this peak value is larger than the previous maximum peak value
//       if(values[i] > max_value){
//         max_value = values[i];
//       } 
//       //if this peak value is smaller than the previous minimum peak value but larger than a background minimum necessary to be considered a peak
//       else if(values[i] < min_value && values[i] > V_PEAK_MIN){
//         min_value = values[i];
//       }
//     }
//   }

//   if(min_value == INFINITY){
//     return 0.00;
//   } else{
//     return (max_value + min_value)/2;
//   }

  
// }
