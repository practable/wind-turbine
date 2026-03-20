/* Wind Turbine Firmware V0.x.x


*/


/*
V0.0.0
Sketch uses 32448 bytes (105%) of program storage space. Maximum is 30720 bytes.
Global variables use 1682 bytes (82%) of dynamic memory, leaving 366 bytes for local variables. Maximum is 2048 bytes.
ruh roh!

// Changing Microcontroller to IoT33 for additional memory, but need to make sure MOSFET switching all still functions
// Also need to check interrupts
Sketch uses 54336 bytes (20%) of program storage space. Maximum is 262144 bytes.
Global variables use 5424 bytes (16%) of dynamic memory, leaving 27344 bytes for local variables. Maximum is 32768 bytes.
// Memory size is fine

*/

// Ruh Rho
//  Sketch uses 42582 bytes (86%) of program storage space. Maximum is 49152 bytes.
// Global variables use 1417 bytes (23%) of dynamic memory, leaving 4727 bytes for local variables. Maximum is 6144 bytes.
// State machine was totally broken but should be fixed now

/*
Sketch uses 40750 bytes (82%) of program storage space. Maximum is 49152 bytes.
Global variables use 1417 bytes (23%) of dynamic memory, leaving 4727 bytes for local variables. Maximum is 6144 bytes.

Sketch uses 39570 bytes (80%) of program storage space. Maximum is 49152 bytes.
Global variables use 1375 bytes (22%) of dynamic memory, leaving 4769 bytes for local variables. Maximum is 6144 bytes.

Sketch uses 39526 bytes (80%) of program storage space. Maximum is 49152 bytes.
Global variables use 1375 bytes (22%) of dynamic memory, leaving 4769 bytes for local variables. Maximum is 6144 bytes.
-working for now, no i2c yet but think that is hardware issue
*/


#include "globals.h"


//TODO Cumulative Hour Logger Do it when you get back!!
// TODO Cumulative Blade Spin Logging
// Flag if equipment has been run, then log all data every hour if equipment has been run in that time.

void setup() {
  Serial.begin(115200);
  delay(2000);
  print_info();  // print the program info -> enables identification of current loaded firmware

  //   while (!Serial) {
  //    delay(1);  // give time for Serial object to start
  //  }

  // Setup IO PIns
  setup_pins();


  // Disable output devices
  // Configure circuit
  disable_esc();
  enable_smoothing();
  enable_load();


  // Set Up i2c Bus
  setupMux();




  // Attach servos & ESC
  yawServo.attach(YAW_PIN, MIN_SERVO_PULSE_WIDTH, MAX_SERVO_PULSE_WIDTH);
  pitchServo.attach(PITCH_PIN, MIN_SERVO_PULSE_WIDTH, MAX_SERVO_PULSE_WIDTH);
  setup_ESC();

  // Write position / Throttle to zero
  esc.write(0);
  yawServo.write(yaw_servo_min);
  pitchServo.write(pitch_servo_min);



  // uint8_t sensors_present = 0;
  json_error("wot", "no Sensors Found yet");
  // Attach I2c Sensors
  for (int i = 0; i < 7; i++) {
    // i2cMux.setPort(i);
    delay(200);
    //  if (bme.begin()) {
    //    Serial.print("{\"info\":\"Found BME280 on Port ");
    //    Serial.print(i);
    //    Serial.println("\"}");
    //    sensors_present = sensors_present | 0x01;
    // }
    //  if (pitot_A.Begin()) {
    //   Serial.print("{\"info\":\"Found Pitot A on Port ");
    //   Serial.print(i);
    //   Serial.println("\"}");
    //   sensors_present = sensors_present | 0x02;
    // }
  }

  if (sensors_present == 0x03) {
    json_error("info", "All Sensors Found");
  }

  Serial.println("is it me u wot bruv");

  // Set up memory and logging
  //memory.get_settings(); no settings for this experiment (yet)

  //  lifeLog.init_log();



  // Start/Calibrate Sensors -> load scales from memory


  delay(1000);  // delay to allow system to settle
  LEDS[0].setDefault(true);
  LEDS[0].callBlink(8, 40, 120);
  Serial.println("end of setup");
}





void loop() {
//  Serial.println("Start of Loop");

  // Json Messenger & State Machine
  jsonStateData_t nextState_data = jsonRX.jsonReadSerialLoop();

  if (nextState_data.cmd_received) {  // If command is receive
    LEDS[0].callBlink(4, 20, 60);
    // This is the bit that parses the command recieved by user, and sets the state machine to go to the correct state
    if (nextState_data.stateEnum != STATE_NULL) {
      smState = nextState_data.stateEnum;
    }
  }

  sm_Run(nextState_data);  // This Runs the state machine in the correct state, and is passed all of the data sent by the last command


  // Timed/timeout functions
  // Do sampling Data at the specified rate

  if (sampleDelay.millisDelay(sampleDelay_mS)) {
    if (samples_written < num_samples_req && samples_written < DATA_ARRAY_SIZE) {  // check to make sure collecting the correct number of samples for the samplerate, and smaller than the

      timestamp_array[samples_written] = millis();
      if (sensors_present & 0x02) {

        Serial.println("sampling airspeed");
        i2cMux.setPort(1);
        sample_airspeed_one();
      }
      //  gen_sense_data = oversample_AI(GENERATOR_VOLTAGE_SENSE_PIN, 3.3, 4); // this done at a different rate below
      // calculate_frequency();

      if (sensors_present & 0x01) {
        Serial.println("sampling BME");
        i2cMux.setPort(0);
        sample_data();  // samples environment sensor
      }
      samples_written++;
    }
  }

  if (v_sampleDelay.millisDelay(1000)) {                                     // slowing down the sample function to allow other things to run
    gen_sense_data = oversample_AI(GENERATOR_VOLTAGE_SENSE_PIN, 3.3, 4, 4);  // these should be sampled constantly I think
    calculate_frequency();
  }

  // Periodic Measurements & limits go here -> they might use data sampled above to make decisions



  // do streaming data at the specified rate
  if (samples_written >= num_samples_req) {  // REMOVED PRINT TIMER because the number of samples taken is already calculated to meet the printing time   // if (printDelay.millisDelay(print_delay_mS)) {
    sampleDelay.resetDelayTime_mS();         // makes sure that the sample loop is synced to the printing loop //moved to try and improve timings (doing this first so next sample is sooner)
    if (streaming_active || snapshop_active) {
      //print the sampled data
      update_json(samples_written, smState);
    }
    samples_written = 0;
  }



  // Time Out Tools and utility loop functions
  ESC_loop();

  if (escStatus == ESC_DISABLED || escStatus == ESC_STOPPED) {
    // do nothing
  } else {
    if (millis() - lastMotorCountTime_mS >= 1000) {
      lifeCounters.motorSeconds++;
    }
  }

  // Servo Loop // in utility functions
  servo_loop();


  // Internal logging functions
  if (logDelay.secondsDelay(memory_update_period_mins * 60)) {
    logData_t stats = lifeLog.get_current();
    stats.motorSeconds += lifeCounters.motorSeconds;
    stats.generatorRotations += gen_rotations;
    stats.yawsCommanded += lifeCounters.yawsCommanded;
    stats.pitchCommanded += lifeCounters.pitchCommanded;
    lifeLog.write_log(stats);
    lifeCounters = {};  // reset global counters
    gen_rotations = 0;
  }

  // Additional data streaming i2c?




  led_indication_handler(gen_sense_data.voltage);
  LEDS[0].performBlink();
}



// Interrupt Functions if Required
// Interrupt on A changing state
void isr_A() {
  // encoder._isr_A();  // example of calling ISR from library
}

// Interrupt on B changing state
void isr_B() {
  //encoder._isr_B();
}
