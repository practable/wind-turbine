/*
Test firmware for brushless DC motor + ESC as wind driving system for the wind turbine remote lab. Simple speed control of motor using a potentiometer.

david.reid@ed.ac.uk
25/08/2025

Derived from dronesaw-prototype firmware by Imogen Heard
https://github.com/practable/drone-seesaw/tree/fw-dev/fw/dronesaw-prototype
and 
https://github.com/Olivabot/arduino-brushless-potentiometer-control
*/

#include <Servo.h>
#include "ms4525do.h"
#include <LiquidCrystal.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

/* 
* An MS4525DO object
*/
bfs::Ms4525do pres;
const float PRESSURE_PA_OFFSET = 125.73;  //pascals, this is the reading from the sensor in still air
const float DENSITY_AIR = 1.20;               //kg/m3
const float K = 1.00;                    //calibration coefficient for the pitot tube

float avg_air_speed = 0;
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
#define ESC_ZERO_uS 800
#define ESC_OPEN_uS 2200
int escSignal;

//potentiometer
#define POT_PIN A0
int potValue;

//timing
unsigned long previousTime = 0;
const unsigned long timeInterval = 100; //millis

void setup() {
   lcd.begin(16, 2);
  //lcd.clear();
  // Print a message to the LCD.

  for (int i=0; i<NUM_AVERAGES;i++){
    air_speeds[i] = 0.0;
  }

  pinMode(ESC_PIN, OUTPUT);
  pinMode(POT_PIN, INPUT);
  esc.attach(ESC_PIN, ESC_MIN_PULSE_WIDTH, ESC_MAX_PULSE_WIDTH);
  esc.write(0);
  delay(1000);

  Serial.begin(115200);
  while(!Serial);
  Wire.begin();
  Wire.setClock(400000);
  /* 
  * I2C address of 0x28, on bus 0, with a -1 to +1 PSI range
  */
  pres.Config(&Wire, 0x28, 1.0f, -1.0f);
  /* Starting communication with the pressure transducer */
  if (!pres.Begin()) {
    Serial.println("Error communicating with sensor");
    while(1){}
  }

  // set up the LCD's number of columns and rows:

 
  

}

void loop() {
  potValue = analogRead(POT_PIN);
  escSignal = map(potValue, 0, 1023, ESC_LOWER_LIMIT, ESC_UPPER_LIMIT);
  esc.write(escSignal);

  if(millis() - previousTime >= timeInterval){
    if (pres.Read()) {
        float airspeed = ConvertToAirSpeed(pres.pres_pa() + PRESSURE_PA_OFFSET);
        avg_air_speed = MovingAverage(airspeed);
      /* Display the data */
        report();
        lcd.setCursor(0, 0);
        lcd.print("ESC = ");
        lcd.print(escSignal);
        lcd.setCursor(0, 1);
        lcd.print("Air Speed = ");
        lcd.print(avg_air_speed);
    }
    previousTime = millis();
  }

}

float ConvertToAirSpeed(float pa_diff){
  return K * sqrt(2*abs(pa_diff)/DENSITY_AIR);
}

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

  return r_avg;
}

void report(){
  Serial.print("{\"t\":");
  Serial.print(millis());
  Serial.print(",\"pot\":");
  Serial.print(potValue);
  Serial.print(",\"esc\":");
  Serial.print(escSignal);
  Serial.print(",\"pa_raw\":");
  Serial.print(pres.pres_pa());
  Serial.print(",\"pa_corrected\":");
  Serial.print(pres.pres_pa() + PRESSURE_PA_OFFSET);
  Serial.print(",\"air_speed\":");
  Serial.print(ConvertToAirSpeed(min(pres.pres_pa() + PRESSURE_PA_OFFSET, 0)));
  Serial.print(",\"avg_air_speed\":");
  Serial.print(avg_air_speed);
  Serial.print(",\"temp\":");
  Serial.print(pres.die_temp_c());
  Serial.println("}");
}
