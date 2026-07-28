



#include "servoESP32.h"


servoESP32::servoESP32() {
}


void servoESP32::attach(const int PWMpin, uint16_t _min_pulse_width, uint16_t _max_pulse_width) {
  ledcAttach(PWMpin, 50, PWM_RES);  // 50 Hz, 12bit resolution
  pwm_pin = PWMpin;
  servoAttached = true;
  min_pulse_width = _min_pulse_width;
  max_pulse_width = _max_pulse_width;
}

void servoESP32::attach(uint16_t _min_pulse_width, uint16_t _max_pulse_width) {
  ledcAttach(pwm_pin, 50, PWM_RES);  // 50 Hz, 12bit resolution
  min_pulse_width = _min_pulse_width;
  max_pulse_width = _max_pulse_width;
}

bool servoESP32::is_attached() {
  return servoAttached;
}

// higher number = faster movement
void servoESP32::set_speed(uint8_t new_speed) {
  speedDivisor = new_speed;
}

void servoESP32::write(float angle) {
  if (servoAttached) {

    //   Serial.print("angle: ");
    //  Serial.println(angle);


    // clamp input
    if (angle > 180) angle = 180;
    if (angle < 0) angle = 0;
    //servoTarget = angle;



    // 1) scale angle to pulse width (µs)
    uint32_t pulse = min_pulse_width + ((uint32_t)angle * (max_pulse_width - min_pulse_width)) / 180;

    // Serial.print("Pulse: ");
    // Serial.println(pulse);

    // 2) convert pulse width to 12-bit duty
    uint32_t duty = (pulse * PWM_MAX) / PWM_PERIOD_US;

    // Serial.print("Duty: ");
    //  Serial.println(duty);
    duty = constrain(duty, 0, 65535);

    ledcWrite(pwm_pin, duty);
    currentPos = angle;
  } else {
    Serial.println("Servo Not Attached to Instance");
  }
}


void servoESP32::write_mS(uint16_t pulse) {
}

void servoESP32::set_position(float angle){
  servoTarget = angle;
  servoESP32::write(angle);
}

void servoESP32::set_target(float angle) {  // set a target for servo position, then use servo_update to drive towards target at definitive rate
  servoTarget = angle;
  // Serial.print("Servo Target: ");
  // Serial.println(servoTarget);
  //  Serial.printf("SET this=%p target=%f\n", this, servoTarget);
  //  delay(2000);
}

float servoESP32::get_target() {
  return servoTarget;
}

float servoESP32::get_position() {
  return currentPos;
}


void servoESP32::set_update_delay(uint32_t newDelay) {  // set a target for servo position, then use servo_update to drive towards target at definitive rate
  update_delay_uS = newDelay;
}


// returns 1 while updating, 0 when in position
int8_t servoESP32::servo_update() {
  float angleError = fabs(servoTarget - currentPos);  // get the current error between target and current position
  //Serial.println(angleError);
  if (angleError > 2.0f) {
    if (currentPos < servoTarget) {
      currentPos += round(angleError / speedDivisor);
    } else {
      currentPos -= round(angleError / speedDivisor);
    }
    servoESP32::write(currentPos);
    return 1;
  } else if (angleError > 1.0f) {
    // Serial.printf("SET this=%p target=%f\n", this, servoTarget);
    //  if (micros() - last_update_uS >= update_delay_uS) {
    // last_update_uS = micros();
    if (currentPos < servoTarget) {
      currentPos++;
    } else {
      currentPos--;
    }
    servoESP32::write(currentPos);
    //  }
    return 1;
  } else if (angleError > 0.1f) {
    currentPos = servoTarget;
    servoESP32::write(servoTarget);
    return 1;
  } else {
    // Serial.print("Target Reached: ");
    // Serial.println(currentPos);
    return 0;
  }
}