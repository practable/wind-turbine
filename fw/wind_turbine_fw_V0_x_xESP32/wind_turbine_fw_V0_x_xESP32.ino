/* Wind Turbine Firmware V0.x.x
 - Written for Arduino Nano Every
 - Author: Imogen Heard
 - Data:   24/03/2026

*/


/*  Changelog
-> adding i2c hardware pinMode lines
Sketch uses 45429 bytes (92%) of program storage space. Maximum is 49152 bytes.
Global variables use 1494 bytes (24%) of dynamic memory, leaving 4650 bytes for local variables. Maximum is 6144 bytes.
- Program stalls after printing first line

-> removing the i2c pullup lines
Sketch uses 45409 bytes (92%) of program storage space. Maximum is 49152 bytes.
Global variables use 1494 bytes (24%) of dynamic memory, leaving 4650 bytes for local variables. Maximum is 6144 bytes.
- program stalls after 2nd line

Sketch uses 45585 bytes (92%) of program storage space. Maximum is 49152 bytes.
Global variables use 1494 bytes (24%) of dynamic memory, leaving 4650 bytes for local variables. Maximum is 6144 bytes.

Sketch uses 45649 bytes (92%) of program storage space. Maximum is 49152 bytes.
Global variables use 1494 bytes (24%) of dynamic memory, leaving 4650 bytes for local variables. Maximum is 6144 bytes.                                                                                                                                                                                                                           

Sketch uses 45881 bytes (93%) of program storage space. Maximum is 49152 bytes.
Global variables use 1495 bytes (24%) of dynamic memory, leaving 4649 bytes for local variables. Maximum is 6144 bytes.



*/

#todo add "pause" state for ESC - i.e. stop running but keep values
# power on / power off state & indication?                                                                                                                                                                                                                              


#include "globals.h"




void setup() {
  Serial.begin(115200);
  setup_pins();
  //  power_off_mux();
  delay(2000);
  print_info();  // print the program info -> enables identification of current loaded firmware
                 //ram.begin();
  //   while (!Serial) {
  //    delay(1);  // give time for Serial object to start
  //  }

  // Setup IO PIns


  //  power_mux();
  // recover_i2c_bus();
  delay(1000);
  // power_cycle_mux();
  // reset_mux();  // (latest update havnt even wired in this pin as able to do hard reset) THIS NEEDS TO GO RIGHT HERE DO NOT MOVE IT!



  // Disable output devices
  // Configure circuit
  disable_esc();

  enable_smoothing();
  enable_load();


  // Set Up i2c Bus
  // reset_mux();
  //
  // setupMux();  // setup also does a reset
  // delay(500);
  // Wire.begin();
  // Wire.setClock(100000);  // 100kHz  / 100000  // 400000
  //delay(100);

  i2c_setup();



  // Attach servos & ESC
  yawServo.attach(YAW_PIN, MIN_SERVO_PULSE_WIDTH, MAX_SERVO_PULSE_WIDTH);
  pitchServo.attach(PITCH_PIN, MIN_SERVO_PULSE_WIDTH, MAX_SERVO_PULSE_WIDTH);
  setup_ESC();

  // Write position / Throttle to zero
  esc.write( 0);
  yawServo.write( yaw_servo_min);
  pitchServo.write( pitch_servo_min);
  // turn off all LEDS, then turn on Yellow and Red, this will be the indicator that the program has stalled looking for I2C sensors
  leds_off();
  delay(300);
  LEDS[LED_RED].turnOn();
  LEDS[LED_YELLOW].turnOn();


  //uint8_t sensors_present = 0; -> this is a global variable now
  // Attach I2c Sensors
  uint8_t attempts = 0;
  // Turn on
  //  while (sensors_present != 0x03 && attempts <= 4) {
  // Serial.print("{\"info\":\"Looking for i2c sensors\", \"attempt\": \"");
  //  Serial.print(attempts);
  //   Serial.println("\"}");

  //  if (ping_i2c(I2C_SERVICE_ADDR)) {
  sensors_present = 0x03;  ///sensors_present | 0x01;
                           // sensors_present = sensors_present | 0x02;
                           // }
                           // /  attempts++;
                           // }
  //  if (attempts > 1) {
  //  power_cycle_mux();
  //  delay(500);
  //
  // recover_i2c_bus();
  // reset_mux();  // THIS NEEDS TO GO RIGHT HERE DO NOT MOVE IT!
  // delay(500);
  //   }
  // attempts++;
  // recover_i2c_bus();
  //  delay(500);
  // reset_mux();
  //   delay(1000);
  //
  // delay(500);

  // if (bme.begin()) {  //bme.begin()) {
  // Serial.print("{\"info\":\"Found BME280");
  // Serial.println("\"}");
  //  BME_port = i;
  //  sensors_present = sensors_present | 0x01;
  //  }
  //  if (pitot_A.Begin()) {
  //   Serial.print("{\"info\":\"Found Pitot A");
  //  Serial.println("\"}");
  // pitot_port = i;
  //
  //}
  //  }

  if (sensors_present == 0x03) {
    //  json_error("info", "All Sensors Found");
  }



  // Set up memory and logging
  memory.get_cal();  // no cal or settings for this experiment (yet) but treat get_cal as init function


  lifeLog.init_log();



  // Start/Calibrate Sensors -> load scales from memory


  delay(1000);  // delay to allow system to settle
  LEDS[LED_BLUE].setDefault(true);
  LEDS[LED_BLUE].callBlink(8, 40, 120);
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

        // Serial.println("sampling airspeed");
        //  i2cMux.setPort(pitot_port);
        // sample_airspeed_one();
      }
      //  gen_sense_data = oversample_AI(GENERATOR_VOLTAGE_SENSE_PIN, 3.3, 4); // this done at a different rate below
      // calculate_frequency();

      if (sensors_present & 0x01) {
        // Serial.println("sampling BME");
        //  i2cMux.setPort(BME_port);
        sample_data();  // samples environment sensor
      }
      samples_written++;
    }
  }

  if (v_sampleDelay.millisDelay(1000)) {                                   // slowing down the sample function to allow other things to run
    gen_sense_data = oversample_AI(GENERATOR_VOLTAGE_SENSE_PIN, 5, 4, 4);  // these should be sampled constantly I think
    dP_sense_data = oversample_AI(dP_VOLTAGE_SENSE_PIN, 5, 4, 4);
    calculate_frequency();
    diff_pressure_Pa = calc_diff_pressure_SQRT(dP_sense_data.voltage);
    air_density_kg_m3 = calculate_air_density(sensorData.pressure_hPa * 100.0f, sensorData.temp_degC, sensorData.humidity_pc);  // dP is in mBar or hPa, must be in Pa for calculator, temp is passed as degC and converted to K in the function
    airspeed_m_s = calculate_airspeed(diff_pressure_Pa, air_density_kg_m3);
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
    json_error("info", "lifetime stats saved to persistant memory");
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
