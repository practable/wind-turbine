 /*  Stepper Motor Tester

// Derived from Dynamics Lab Firmware for uStepperS32. Simplified to act as a user interface for testing stepper motors and using stepper motors as driving elements for other test equipment


Written By:
Imogen Heard
03/03/2025




*/




#include "globals.h"







void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(1);  // give time for Serial object to start
  }
  Serial.print("\n{\"model\":\"");
  Serial.print(EXPERIMENT_NAME);
  Serial.print("\",\"version\":\"");
  Serial.print(FIRMWARE_VERSION);
  Serial.print("\",\"fw-developed-by\":\"");
  Serial.print(DEVELOPER);
  Serial.println("\"}");

  jsonRX.jsonBegin();  // Start the json library to accept commands over serial connection
//  mpu_setup();
  //get_offset_from_memory(); // <-depreciated // get encoder_offset from persistant memory before stepper setup (does nothing atm)
  stepper_setup();


//  cal = memory.get_cal();
//  if (cal.calValid) {
//    persistant_encoder_offset = cal.calData;
//  } else {
 //   persistant_encoder_offset = 0;
 // }

  stepper.encoder.setHomeActual(persistant_encoder_offset);  //  fixed value -> ENCODER_HOME_OFFSET

 // servo_pos = false;
  // fix for resetting servo at startup
 // servo.attach(SERVO_PPM_PIN, SERVO_ZERO_uS);
 // servo_attach_time_mS = millis();
 // servo.writeMicroseconds(SERVO_OPEN_uS);
 // servo_pos = true;
  beacon.begin(true);
  beacon.setDefault(true);
  beacon.callBlink();
  // pinMode(LED_BEACON, OUTPUT);
  //  digitalWrite(LED_BEACON, true);
}



void loop() {


  jsonStateData nextState_data = jsonRX.jsonReadSerialLoop();



  if (nextState_data.cmd_received) {  // If command is receive   //delay(10);

    if (smState == STATE_DEMO) {
      end_demo();
    }

    beacon.callBlink(4);

    last_command_rx_mS = millis();

    const char* cmd = jsonRX.getCMDkey(nextState_data.cmdState);  // I feel like the entire point of using ENUMs is being totally lost by doing this, but it is working

    // This section here is mostly for debugging
    Serial.print("{\"rx-cmd\":\"");
    Serial.print(cmd);
    Serial.print("\",\"datatype\":\"");
    Serial.print(jsonRX.getDataType(nextState_data.data_type));
    Serial.print("\",\"data\":\"");
    if (nextState_data.data_type == INTEGER) Serial.print(nextState_data.numeric);  //std::cout << nextState_data.numeric;
    if (nextState_data.data_type == FLOAT) Serial.print(nextState_data.floatData);  //std::cout << nextState_data.floatData;
    if (nextState_data.data_type == CSTRING) Serial.print(nextState_data.msg);      //std::cout << nextState_data.msg;
    if (nextState_data.data_type == EMPTY) Serial.print("n/a");                     //std::cout << "n/a";
    Serial.println("\"}");

    // This is the bit that parses the command recieved by user, and sets the state machine to go to the correct state
    switch (nextState_data.cmdState) {
      case STOP:
        smState = STATE_STOP;
        break;
      case START:
        smState = STATE_START;
        break;
      case SET_SPEED_HZ:
        smState = STATE_SET_SPEED_HZ;
        break;
      case SET_SPEED_RPM:
        smState = STATE_SET_SPEED_RPM;
        break;
      case HOME:
        smState = STATE_HOME;
        break;
      case CALIBRATE:
        smState = STATE_CALIBRATE;
        break;
      case FREEWHEEL:
        smState = STATE_FREEWHEEL;
        break;
      case BRAKE:
        smState = STATE_BRAKE;
        break;
      case GOTO:
        smState = STATE_GOTO;
        break;
      case MOVE:
        smState = STATE_MOVE;
        break;
      case SAMPLERATE:
        smState = STATE_SAMPLERATE;
        break;
      case PRINTRATE:
        smState = STATE_PRINTRATE;
        break;
      case STARTSTREAM:
        smState = STATE_STARTSTREAM;
        break;
      case STOPSTREAM:
        smState = STATE_STOPSTREAM;
        break;
      case SNAPSHOT:
        smState = STATE_SNAPSHOT;
        break;
      case SNAPTIME:
        smState = STATE_SNAPTIME;
        break;
      case PING:
        smState = STATE_PING;
        break;
      case OFFSET:
        smState = STATE_OFFSET;
        break;
      case SETSECRET:
        smState = STATE_SETSECRET;
        break;
      case SETCAL:
        smState = STATE_SETCAL;
        break;
      case GETCAL:
        smState = STATE_GETCAL;
        break;
      case DEMO:
        smState = STATE_DEMO;
        break;
      case HELP:
        smState = STATE_HELP;
        break;
      default:
        // std::cout << "{\"WARNING\":\"Unrecognised cmdState\"}" << std::endl;
        Serial.println("{\"WARNING\":\"Unrecognised cmdState (loop)\"}");
        break;
    }
  }



  sm_Run(nextState_data);  // This Runs the state machine in the correct state, and is passed all of the data sent by the last command



  /* Get new sensor events with the readings */
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // Do sampling Data at the specified rate
  if (sampleDelay.millisDelay(sampleDelay_mS)) {                                   // added OR if samples written has been reset to 0 after printing || samples_written == 0
    if (samples_written < num_samples_req && samples_written < DATA_ARRAY_SIZE) {  // check to make sure collecting the correct number of samples for the samplerate, and smaller than the
      timestamp_array[samples_written] = millis();
      encode_array[samples_written] = stepper.encoder.getAngle();
    //  accX_array[samples_written] = ((a.acceleration.x / G_CONST) - acc_offset.X);  // - acc_offset.X;  //mpu.GetAccX();
     // accY_array[samples_written] = ((a.acceleration.y / G_CONST) - acc_offset.Y);  /// - acc_offset.Y;  //mpu.GetAccY();
    //  accZ_array[samples_written] = ((a.acceleration.z / G_CONST) - acc_offset.Z);  // Added 0.3 offset due to sensor calibration issue  // - acc_offset.Z;  //mpu.GetAccZ();
    //  gyroX_array[samples_written] = g.gyro.x - gyro_offset.X;                      // mpu.GetGyroX();
    //  gyroY_array[samples_written] = g.gyro.y - gyro_offset.Y;                      //mpu.GetGyroY();
    //  gyroZ_array[samples_written] = g.gyro.z - gyro_offset.Z;                      //mpu.GetGyroZ();
      samples_written++;
    }
    // else if (samples_written == DATA_ARRAY_SIZE) {
    // we have written our last sample to the array, if it was a string, would append with a /n
    // but as floats this isnt needed
    // }
  }

  // do streaming data at the specified rate
  if (streaming_active || snapshop_active) {
    // if (printDelay.millisDelay(print_delay_mS)) {
    if (samples_written >= num_samples_req) {  // REMOVED PRINT TIMER
      sampleDelay.resetDelayTime_mS();         // makes sure that the sample loop is synced to the printing loop //moved to try and improve timings (doing this first so next sample is sooner)
      //print the sampled data
      update_json(samples_written);
      samples_written = 0;
    }
    if (snapshop_active) {
      if (millis() - snapshot_starttime_mS >= snapshot_timer_mS) {
        snapshop_active = false;
      }
    }
  }

  // Fix for servo chattering, servo is attached during PING state, and unattached on timer
  if (servo.attached()) {
    if (millis() - servo_attach_time_mS >= SERVO_TIMEOUT_mS) {
      servo.detach();
    }
  }

  // Timeouts & stall check for running state
  if (motorState == RUNNING) {
  //  if (check_for_stall()) {  // Stall detection should run in every state while the motor is running
      //Serial.println("Motor Maybe Stalled"); warning is generated from stall check function
  //    smState = STATE_STOP;
  //  }
    if (millis() - last_command_rx_mS >= RUNNING_MODE_TIMEOUT_S * 1000) {  // running mode timeout
      Serial.println(F("{\"WARNING\":\"Running Mode - Time Out\"}"));
      beacon.callBlink(8, 500, 500);
      smState = STATE_STOP;
    }
  }

  if (motorState == MOMENTARY && smState != STATE_DEMO) {
    if (millis() - last_command_rx_mS >= 10000) {
      Serial.println(F("{\"INFO\":\"Momentary state ended\"}"));
      motorState = STOPPED;
    }
  }

  // Check if motor is not in FREE state
  if (motorState != FREE) {
   // Serial.println("motor not in free state");
    if (millis() - last_command_rx_mS >= FREEWHEEL_BRAKE_TIMEOUT_S * 1000) {  // makes sure brake mode is set to freewheel to avoid heating motor when not in use
      Serial.println(F("{\"INFO\":\"Freewheel Brake Mode Applied\"}"));
      smState = STATE_FREEWHEEL;
      beacon.callBlink(8, 1000, 1000);
    }
  }

  beacon.performBlink();  // loop function for the LED

}
