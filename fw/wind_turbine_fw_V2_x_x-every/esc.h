#pragma once

#include "globals.h"

#include <Arduino.h>


void throttle_reset() {
  for (int i = 0; i < 40; i++) {
    esc.write(i);
    delay(20);
  }
  for (int i = 40; i >= 0; i--) {
    esc.write(i);
    delay(20);
  }
  esc.write(0);  // just to make sure it does go to 0
}


void disable_esc() {
  digitalWrite(ESC_ENABLE_PIN, HIGH);  // disable fan
}

void enable_esc() {
  digitalWrite(ESC_ENABLE_PIN, LOW);
  delay(1000);
  // needs function to move throttle?
  throttle_reset();
  delay(1000);
}

float estimate_rpm(float escVal = 0) {
  // to be filled in later if required
  return escVal;
}

void setup_ESC() {
  // pinMode(ESC_SPEED_PPM_PIN, OUTPUT);
  esc.attach(ESC_SPEED_PPM_PIN, ESC_MIN_PULSE_WIDTH, ESC_MAX_PULSE_WIDTH);
  esc.write(0);
}

void stop_ESC() {
  esc.write(0);
  escStatus = ESC_STOPPED;
  fan_speed_target = 0;
  fan_speed_current = 0;
}


uint32_t lastMotorUpdate_mS = 0;



void ESC_loop() {
  if (escStatus != ESC_DISABLED) {
    if (fan_speed_current > 20) {
      uint32_t currentTime = millis();
      motorMillis = motorMillis + (currentTime - lastMotorCountTime_mS);  // motor millis runs up and is tallyed into hours periodically User display can take the existing recalled values and add them together for user
      lastMotorCountTime_mS = currentTime;
    }
    if (escStatus == ESC_BUMP) {
      delay(1);  // bug fix for more consistant operation when bumping
    }
    if (escStatus != ESC_STOPPED) {
      //  Serial.println("!= ESC_STOPPED");
      if (millis() - esc_active_time_mS >= (FAN_TIMEOUT_S)*1000) {  // start slowing down fan when timer runs out
        fan_speed_target = 0;
        escStatus = ESC_STOPPING;
      }
    }
    if (escStatus == ESC_STOPPING) {
      //  Serial.println("== ESC_STOPPING");
      if (fan_speed_current <= 1) {
        fan_speed_current = 0;
        fan_speed_target = 0;
        esc.write(0);  // make sure fan is actually at 0
        escStatus = ESC_STOPPED;
      }
    }
    if (millis() - esc_active_time_mS >= (ESC_TIMEOUT_S * 1000)) {  // after an additional 100 seconds, power off esc
      //Serial.println("TIMEOUT");
      fan_speed_target = 0;
      esc.write(0);
      disable_esc();
      escStatus = ESC_DISABLED;
    }
    if (escStatus == ESC_RUNNING && fan_speed_target == 0 && fan_speed_current == 0) {
      //Serial.println("== ESC_RUNNING and everything 0");
      esc.write(0);
      escStatus = ESC_STOPPED;
    }
    if (fan_speed_current != fan_speed_target) {
      //  Serial.println("fan_speed != fan_target");
      //  Serial.print(fan_speed_current);
      if (millis() - lastMotorUpdate_mS >= MOTOR_UPDATE_DELAY_mS) {
        if (fan_speed_current > fan_speed_target) {
          fan_speed_current -= 1;
        } else {
          fan_speed_current += 1;
        }
        lastMotorUpdate_mS = millis();
      }

      if (fan_speed_current <= 0) {
        fan_speed_current = 0;  // prevent edge cases where user inputs float value that isnt truncated exactly at 0
        fan_speed_target = 0;
        escStatus = ESC_STOPPED;
      }
      if (fan_speed_current >= fan_speed_max) {
        fan_speed_current = fan_speed_max;
      }
      if (escStatus != ESC_STOPPING) {
        // absDiff(fan_speed_current, fan_speed_target)
        if (fabs(fan_speed_current - fan_speed_target) < 0.9) {  // if we are within 0.9 of correct, go to target value directly
          fan_speed_current = fan_speed_target;
          escStatus = ESC_RUNNING;
        }
      }
      esc.write(fan_speed_current);
    }
  }
}