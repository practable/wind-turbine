


#include "esc.h"



ESC::ESC() {
}


const char ESC::esc_stateNames[8][12] = {
  "INIT",
  "DISABLED",
  "ENABLED",
  "RUNNING",
  "BUMP",
  "STOPPING",
  "STOPPED"
};


void ESC::setup_ESC(int speed_ppm_pin, int min_pulse, int max_pulse) {
  ESC::disable_esc();
  // pinMode(ESC_SPEED_PPM_PIN, OUTPUT);
  if (!servoESP32::is_attached()) {
    servoESP32::attach(speed_ppm_pin, min_pulse, max_pulse);
  }
  servoESP32::write(0);
}

void ESC::setup_ESC() {
  ESC::disable_esc();
  if (!servoESP32::is_attached()) {
    servoESP32::attach(throttle_ppm_pin);
  }
  servoESP32::write(0);
}


void ESC::set_throttle(uint16_t throttle) {
  currentThrottle = throttle;
  servoESP32::write(throttle);
}


void ESC::set_throttle_target(uint16_t new_throttle_target) {
  targetThrottle = new_throttle_target;
  esc_active_time_mS = millis();
  lastMotorCountTime_mS = millis();
 // ESC::start_bump();
}

void ESC::start_bump() {
  currentThrottle = throttleBumpSpeed;
  servoESP32::write(currentThrottle);
  escStatus = ESC_BUMP;
}

void ESC::esc_brake() {
  escStatus = ESC_STOPPING;
}

void ESC::throttle_reset() {
  for (int i = 0; i < 40; i++) {
    servoESP32::write(i);
    delay(20);
  }
  for (int i = 40; i >= 0; i--) {
    servoESP32::write(i);
    delay(20);
  }
  servoESP32::write(0);  // just to make sure it does go to 0
}


void ESC::disable_esc() {
  digitalWrite(enable_pin, HIGH);  // disable fan
  escStatus = ESC_DISABLED;
}

void ESC::enable_esc() {
  digitalWrite(enable_pin, LOW);
  delay(1000);
  // needs function to move throttle?
  ESC::throttle_reset();
  escStatus = ESC_ENABLED;
  delay(1000);
}

ESC::escStatus_t ESC::get_status() {
  return ESC::escStatus;
}

float ESC::estimate_rpm(float escVal) {
  // to be filled in later if required
  return escVal;
}




void ESC::ESC_loop() {

  if (escStatus != ESC_DISABLED) {
    if (currentThrottle > 20) {
      uint32_t currentTime = millis();
      motorMillis = motorMillis + (currentTime - lastMotorCountTime_mS);  // motor millis runs up and is tallyed into hours periodically User display can take the existing recalled values and add them together for user
      lastMotorCountTime_mS = currentTime;
    }
    if (escStatus == ESC_BUMP) {
      delay(1);  // bug fix for more consistant operation when bumping
    }
    if (escStatus != ESC_STOPPED) {
      //  Serial.println("!= ESC_STOPPED");
      if (millis() - esc_active_time_mS >= (fan_timeout_S)*1000) {  // start slowing down fan when timer runs out
        targetThrottle = 0;
        escStatus = ESC_STOPPING;
      }
    }
    if (escStatus == ESC_STOPPING) {
      //  Serial.println("== ESC_STOPPING");
      if (currentThrottle <= 1) {
        currentThrottle = 0;
        targetThrottle = 0;
        servoESP32::write(0);  // make sure fan is actually at 0
        escStatus = ESC_STOPPED;
      }
    }
    if (millis() - esc_active_time_mS >= (esc_timeout_S * 1000)) {  // after an additional 100 seconds, power off esc
      //Serial.println("TIMEOUT");
      targetThrottle = 0;
      servoESP32::write(0);
      disable_esc();
      escStatus = ESC_DISABLED;
    }
    if (escStatus == ESC_RUNNING && targetThrottle == 0 && currentThrottle == 0) {
      //Serial.println("== ESC_RUNNING and everything 0");
      servoESP32::write(0);
      escStatus = ESC_STOPPED;
    }
    if (currentThrottle != targetThrottle) {
      //  Serial.println("fan_speed != fan_target");
      //  Serial.print(fan_speed_current);
      if (currentThrottle > targetThrottle) {
        currentThrottle -= 1;
      } else {
        currentThrottle += 1;
      }
      if (currentThrottle < 0) {
        currentThrottle = 0;  // prevent edge cases where user inputs float value that isnt truncated exactly at 0
        targetThrottle = 0;
        escStatus = ESC_STOPPED;
      }
      if (currentThrottle >= throttle_max) {
        currentThrottle = throttle_max;
      }
      if (escStatus != ESC_STOPPING) {
        // absDiff(float, float) replaced with fabs((float - float))
        if (fabs(currentThrottle - targetThrottle) < 0.9) {  // if we are within 0.9 of correct, go to target value directly
          currentThrottle = targetThrottle;
          escStatus = ESC_RUNNING;
        }
      }
      servoESP32::write(currentThrottle);
    }
  }
}