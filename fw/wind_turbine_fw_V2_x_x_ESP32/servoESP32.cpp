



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


void servoESP32::write(float angle) {
  if (servoAttached) {

      Serial.print("angle: ");
     Serial.println(angle);


    // clamp input
    if (angle > 180) angle = 180;
    if (angle < 0) angle = 0;

    // 1) scale angle to pulse width (µs)
    uint32_t pulse = min_pulse_width + ((uint32_t)angle * (max_pulse_width - min_pulse_width)) / 180;

    // Serial.print("Pulse: ");
    // Serial.println(pulse);

    // 2) convert pulse width to 12-bit duty
    uint32_t duty = (pulse * PWM_MAX) / PWM_PERIOD_US;

    Serial.print("Duty: ");
    Serial.println(duty);
    duty = constrain(duty, 0, 65535);

    ledcWrite(pwm_pin, duty);
  } else {
    Serial.println("Servo Not Attached to Instance");
  }
}


void servoESP32::write_mS(uint16_t pulse) {
}