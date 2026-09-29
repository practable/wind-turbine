#include "esp32-hal.h"

#include "esc.h"

ESC::ESC() {}

void ESC::setup_ESC(int speed_ppm_pin, int min_pulse, int max_pulse) {
    pinMode(enable_pin, OUTPUT);
    ESC::disable_esc();
    // pinMode(ESC_SPEED_PPM_PIN, OUTPUT);
    if (!servo.is_attached()) {
        servo.attach(speed_ppm_pin, min_pulse, max_pulse);
    }
    currentThrottle = 0;
    targetThrottle = 0;
    servo.set_position(0);
}

void ESC::setup_ESC() {
    pinMode(enable_pin, OUTPUT);
    ESC::disable_esc();
    if (!servo.is_attached()) {
        servo.attach(throttle_ppm_pin, 1000, 2700);
    }
    currentThrottle = 0;
    targetThrottle = 0;
    servo.set_position(0);
}

// use this higher level function OUTSIDE of this library. to directly set the throttle.
// INSIDE the library, just use servo.set_position
void ESC::set_throttle(uint16_t throttle) {
    currentThrottle = throttle;
    targetThrottle = throttle;
    servo.set_position(throttle);
    //   esc_active_time_mS = millis();
    //  lastMotorCountTime_mS = millis();
    escStatus = ESC_START;
}

void ESC::set_throttle_target(uint16_t new_throttle_target) {
    targetThrottle = new_throttle_target;
    // servo.set_target(targetThrottle);   // do not use this because we are not using the servo library functions internally.
    //  esc_active_time_mS = millis();
    //  lastMotorCountTime_mS = millis();
    escStatus = ESC_START;
    // ESC::start_bump();
}

int16_t ESC::get_current_throttle() { return currentThrottle; }

int16_t ESC::get_throttle_target() { return targetThrottle; }

void ESC::start_bump() {
    currentThrottle = throttleBumpSpeed;
    servo.set_position(currentThrottle);
    escStatus = ESC_BUMP;
}

void ESC::esc_brake() { escStatus = ESC_STOPPING; }

void ESC::esc_alarm() { escStatus = ESC_ALARM; }

void ESC::throttle_reset() {
    for (int i = 0; i < 60; i += 6) {
        servo.set_position(i);
        delayMicroseconds(8);
    }
    for (int i = 60; i >= 0; i -= 6) {
        servo.set_position(i);
        delayMicroseconds(8);
    }
    servo.set_position(0); // just to make sure it does go to 0
}

void ESC::disable_esc() {
    digitalWrite(enable_pin, HIGH); // disable esc
    ESC_disabled = true;
    escStatus = ESC_DISABLED;
}

void ESC::enable_esc() {
    digitalWrite(enable_pin, LOW);
    ESC_disabled = false;
    delay(1000);
    // needs function to move throttle?
    ESC::throttle_reset();
    if (escStatus == ESC_DISABLED) {
        escStatus = ESC_ENABLED; // only set this flag if the state was previously disabled
    }
    delay(1000);
}

// ESC::
escStatus_t ESC::get_status() { return escStatus; }

float ESC::estimate_rpm(float escVal) {
    // to be filled in later if required
    return escVal;
}

const char ESC::esc_stateNames[11][12] = {"INIT", "DISABLED", "ENABLED", "START", "RAMP", "RUNNING", "BUMP", "STOPPING", "TIMEOUT", "ALARM", "STOPPED"};

escStatus_t ESC::ESC_loop() {

    //  Serial.print(esc_stateNames[escStatus]);
    //  Serial.print(" Target: ");
    //   Serial.print(targetThrottle);
    //   Serial.print(" Throttle: ");
    //   Serial.println(currentThrottle);

    if (escStatus == ESC_ALARM) {
        servo.set_position(0);
        currentThrottle = 0;
        targetThrottle = 0;
    }

    if (escStatus == ESC_DISABLED) {
        //   if (digitalRead(enable_pin) == LOW) {     // I like this check but have not independently confirmed so disabling for now
        //       ESC::disable_esc();
        // }
    }

    if (escStatus == ESC_START) {
        if (ESC_disabled) {
            ESC::enable_esc();
        }
        esc_active_time_mS = millis();
        lastMotorCountTime_mS = esc_active_time_mS;
        escStatus = ESC_RAMP; // new paradigm for this state machine, whenever a state is changed, return the function so it will reprint the debug message
        return escStatus;
    }

    if (escStatus == ESC_RAMP) {
        // first check target throttle range
        if (targetThrottle < 1) {
            targetThrottle = 0;
        }
        if (targetThrottle >= throttle_max) {
            targetThrottle = throttle_max;
        }

        // Ramp throttle to target value
        if (fabs(currentThrottle - targetThrottle) < 1) { // if throttle is within 1 of target, go direct
            currentThrottle = targetThrottle;
            servo.set_position(currentThrottle);
            if (currentThrottle == 0) {
                escStatus = ESC_STOPPING;
                return escStatus;
            } else {
                escStatus = ESC_RUNNING;
                return escStatus;
            }
        } else { // throttle is not within range of target, move it there slowly
                 // delay(1); // slow down ramping (for now)
            if (currentThrottle > targetThrottle) {
                currentThrottle -= 1;
            } else {
                currentThrottle += 1;
            }
            // prevent edge cases where user inputs float value that isnt truncated exactly at 0 or exceeds the maximum
            if (currentThrottle < 0) {
                currentThrottle = 0;
                // targetThrottle = 0;
            }
            if (currentThrottle > throttle_max) {
                currentThrottle = throttle_max;
            }
            servo.set_position(currentThrottle); // update output with position
        }
        return escStatus;
    }

    if (escStatus == ESC_RUNNING) {
        // manage timeout function

        if (millis() - esc_active_time_mS >= (fan_timeout_S * 1000)) { // start slowing down fan when timer runs out
            targetThrottle = 0;

            //  Serial.println("FAN TIMEOUT");
            escStatus = ESC_TIMEOUT;
            return escStatus;
        }
        if (targetThrottle < 1) {
            escStatus = ESC_STOPPING;
            return escStatus;
        }
    }

    if (escStatus == ESC_BUMP) {
        escStatus = ESC_RAMP;
        return escStatus;
    }

    if (escStatus == ESC_TIMEOUT) {
        targetThrottle = 0;   // reassert
        escStatus = ESC_RAMP; // send back to ramp state to ramp down
        return escStatus;
    }

    if (escStatus == ESC_STOPPING) {
        targetThrottle = 0;
        // check that everything is at 0?
        // this state probably not needed right now
        if (currentThrottle > 0) {
            escStatus = ESC_RAMP;
        } else {
            escStatus = ESC_STOPPED;
        }
        return escStatus;
    }

    if (escStatus == ESC_STOPPED) {
        // Handle the energy saving timeout function
        if (millis() - esc_active_time_mS >= (esc_timeout_S * 1000)) { // after an additional (lots) seconds, power off esc
            targetThrottle = 0;
            servo.set_position(0);
            disable_esc();
            escStatus = ESC_DISABLED;
            return escStatus;
        }
    }

    return escStatus;
}

/* OLD Messy, Depreciated? Hopefully
escStatus_t ESC::ESC_loop() {

    servo.servo_update(); // loop function to update throttle position over time

    //   Serial.println(esc_stateNames[escStatus]);

    if (escStatus == ESC_START) {
        // esc_active_time_mS = millis();
        // lastMotorCountTime_mS = millis();
        escStatus = ESC_RUNNING;
    }

    if (escStatus != ESC_DISABLED) {
        if (currentThrottle > 20) {
            uint32_t currentTime = millis();
            motorMillis = motorMillis + (currentTime - lastMotorCountTime_mS); // motor millis runs up and is tallyed into hours periodically User display can take the existing recalled values and add
them together for user lastMotorCountTime_mS = currentTime;
        }
        if (escStatus == ESC_BUMP) {
            delay(1); // bug fix for more consistant operation when bumping
        }
        if (escStatus != ESC_STOPPED) {
            //  Serial.println("!= ESC_STOPPED");
            if (millis() - esc_active_time_mS >= (fan_timeout_S * 1000)) { // start slowing down fan when timer runs out
                targetThrottle = 0;
                servo.set_target(0);
                Serial.println("FAN TIMEOUT");
                escStatus = ESC_STOPPING;
            }
        }
        if (escStatus == ESC_STOPPING) {
            //  Serial.println("== ESC_STOPPING");
            if (currentThrottle <= 1) {
                currentThrottle = 0;
                targetThrottle = 0;
                servo.set_position(0); // make sure fan is actually at 0
                escStatus = ESC_STOPPED;
            }
        }
        if (millis() - esc_active_time_mS >= (esc_timeout_S * 1000)) { // after an additional 100 seconds, power off esc
            // Serial.println("TIMEOUT");
            targetThrottle = 0;
            servo.set_position(0);
            disable_esc();
            escStatus = ESC_DISABLED;
        }
        if (escStatus == ESC_RUNNING && targetThrottle == 0 && currentThrottle == 0) {
            // Serial.println("== ESC_RUNNING and everything 0");
            servo.set_position(0);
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
                currentThrottle = 0; // prevent edge cases where user inputs float value that isnt truncated exactly at 0
                targetThrottle = 0;
                escStatus = ESC_STOPPED;
            }
            if (currentThrottle >= throttle_max) {
                currentThrottle = throttle_max;
            }
            if (escStatus != ESC_STOPPING) {
                // absDiff(float, float) replaced with fabs((float - float))
                if (fabs(currentThrottle - targetThrottle) < 0.9) { // if we are within 0.9 of correct, go to target value directly
                    currentThrottle = targetThrottle;
                    servo.set_position(currentThrottle);
                    escStatus = ESC_RUNNING;
                }
            }
            // servoESP32::write(currentThrottle);  // this should be entirely handled by servo update
        }
    } // if !ESC_DISABLED
    return escStatus;
}



*/