
#include "globals.h"
#include <math.h>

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


void sample_data() {
  if (i2c_attempts < 10) {
    // sensorData = get_i2c_data();

    sensors_event_t temp_event, pressure_event, humidity_event;
    bme_temp->getEvent(&temp_event);
    bme_pressure->getEvent(&pressure_event);
    bme_humidity->getEvent(&humidity_event);
    ambient_temp[samples_written] = temp_event.temperature;
    ambient_press[samples_written] = pressure_event.pressure;
    ambient_humid[samples_written] = humidity_event.relative_humidity;

    if (isnan(temp_event.temperature)) {  // will make i2c fallover to default vals if no valid response
      i2c_attempts++;
    } else {
      i2c_attempts = 0;
    }

    //sensorData.temp_degC = 23.0;
    //sensorData.pressure_hPa = 1002.4;
    // sensorData.humidity_pc = 40.0;
    //   ambient_temp[samples_written] = sensorData.temp_degC;      //sensorData.temp_degC; //temp_event.temperature;
    //   ambient_press[samples_written] = sensorData.pressure_hPa;  //sensorData.pressure_hPa;// pressure_event.pressure;
    //  ambient_humid[samples_written] = sensorData.humidity_pc;   //sensorData.humidity_pc;//humidity_event.relative_humidity;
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
  for (uint16_t i = 0; i < sizeof(OUTPUT_PINS) / sizeof(OUTPUT_PINS[0]); i++) {
    pinMode(OUTPUT_PINS[i], OUTPUT);
    digitalWrite(OUTPUT_PINS[i], LOW);
  }
  // set up interrupt for frequency measurement
  pinMode(COMPARATOR_INTERRUPT_PIN, INPUT);                                       // should attach interrupt later
  attachInterrupt(digitalPinToInterrupt(COMPARATOR_INTERRUPT_PIN), isr, RISING);  // interrupt 0 is pin 2  // falling because waveform is cleaner
  // Set init states for pins in setup
  digitalWrite(I2C_RESET_PIN, HIGH);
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
