
#include "globals.h"

#pragma once

void print_info() {
  Serial.print("\n{\"model\":\"");
  Serial.print(EXPERIMENT_NAME);
  Serial.print("\",\"version\":\"");
  Serial.print(FIRMWARE_VERSION);
  Serial.print("\",\"fw-developed-by\":\"");
  Serial.print(DEVELOPER);
  Serial.println("\"}");
}

inline float absDiff(float a, float b) {
  float d = a - b;
  return (d < 0) ? -d : d;
}


void sample_bme_sensor() {
  if (i2c_attempts < 10) {
    sensors_event_t temp_event, pressure_event, humidity_event;
    bme_temp->getEvent(&temp_event);
    bme_pressure->getEvent(&pressure_event);
    bme_humidity->getEvent(&humidity_event);
    ambient_temp[samples_written] = temp_event.temperature;             //sensorData.temp_degC;      //sensorData.temp_degC; //temp_event.temperature;
    ambient_press[samples_written] = pressure_event.pressure;           //sensorData.pressure_hPa;  //sensorData.pressure_hPa;// pressure_event.pressure;
    ambient_humid[samples_written] = humidity_event.relative_humidity;  //sensorData.humidity_pc;   //sensorData.humidity_pc;//humidit
  }
}

void sample_i2c_remote() {
  if (i2c_attempts < 10) {
    // sensorData = get_i2c_data();

    //sensors_event_t temp_event, pressure_event, humidity_event;
    // bme_temp->getEvent(&temp_event);
    // bme_pressure->getEvent(&pressure_event);
    // bme_humidity->getEvent(&humidity_event);
    //sensorData.temp_degC = 23.0;
    //sensorData.pressure_hPa = 1002.4;
    // sensorData.humidity_pc = 40.0;
    ambient_temp[samples_written] = 22.0;     //sensorData.temp_degC;      //sensorData.temp_degC; //temp_event.temperature;
    ambient_press[samples_written] = 1000.0;  //sensorData.pressure_hPa;  //sensorData.pressure_hPa;// pressure_event.pressure;
    ambient_humid[samples_written] = 40.0;    //sensorData.humidity_pc;   //sensorData.humidity_pc;//humidity_event.relative_humidity;
                                              //arbitaryData++;  // just a placeholder to generate moving data
  } else {
    ambient_temp[samples_written] = 23.0;     //sensorData.temp_degC; //temp_event.temperature;
    ambient_press[samples_written] = 1002.4;  //sensorData.pressure_hPa;// pressure_event.pressure;
    ambient_humid[samples_written] = 40.0;
  }
  //Serial.println(humidity_event.relative_humidity);
}


void setup_pins() {
  // set up LED pins
  for (int i = 0; i < 4; i++) {
    LEDS[i].begin(true);
    delay(300);
  }
  // set up all other output pins
  for (uint16_t i = 0; i < sizeof(OUTPUT_PINS) / sizeof(OUTPUT_PINS[0]); i++) {  //sizeof(OUTPUT_PINS) / sizeof(OUTPUT_PINS[0])
    //Serial.print("Testing OP: ");
   // Serial.print(OUTPUT_PINS[i]);
  //  Serial.print("  , iteration: ");
 //   Serial.println(i);
    pinMode(OUTPUT_PINS[i], OUTPUT);
    digitalWrite(OUTPUT_PINS[i], LOW);
  }
  // pinMode(LOAD_ENABLE_PIN, OUTPUT);
  // pinMode(CAP_ENABLE_PIN, OUTPUT);
  digitalWrite(ESC_ENABLE_PIN, LOW);
  // pinMode(YAW_PIN, OUTPUT);
  // pinMode(PITCH_PIN, OUTPUT);
  //  pinMode(ESC_SPEED_PPM_PIN, OUTPUT);  // this breaks i2c GPIO19

  // Set up input pins
  // these pins are not used directly, but are connected to ADC inputs so put in high impedance mode to reduce impact on measurements
  pinMode(GENERATOR_VOLTAGE_SENSE_PIN, INPUT);
  pinMode(dP_VOLTAGE_SENSE_PIN, INPUT);

  // Unused i2c pins must be in High Impedance so i2c main and i2c spare can be shorted together
  // pinMode(SDA_DEPREC, INPUT_PULLUP);
  // pinMode(SCL_DEPREC, INPUT_PULLUP);

  // pinMode(INPUT_ONLY_MASK_PIN, INPUT);


  // set up interrupt for frequency measurement
 // pinMode(COMPARATOR_INTERRUPT_PIN, INPUT);                                       // should attach interrupt later
//  attachInterrupt(digitalPinToInterrupt(COMPARATOR_INTERRUPT_PIN), isr, RISING);  // interrupt 0 is pin 2  // falling because waveform is cleaner
  // Set init states for pins in setup
}

void leds_off() {
  for (int i = 0; i < 4; i++) {
    LEDS[i].turnOff();
  }
}


void servo_loop() {
  if (yaw_servo_pos != yaw_servo_target) {
    if (yaw_servo_pos < yaw_servo_target) {
      yaw_servo_pos++;
    } else {
      yaw_servo_pos--;
    }
    yawServo.write(yaw_servo_pos);
  }

  if (pitch_servo_pos != pitch_servo_target) {
    if (pitch_servo_pos < pitch_servo_target) {
      pitch_servo_pos++;
    } else {
      pitch_servo_pos--;
    }
    pitchServo.write(pitch_servo_pos);
  }
}
