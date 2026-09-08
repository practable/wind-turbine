/*   Servo Method for ESP32 3.x.x  Core

Replicating the Native Arduino Servo methods as closely as possible
    
Imogen Wren
01/06/2026

*/






#ifndef servoESP32_h
#define servoESP32_h

#if (ARDUINO >= 100)
#include <Arduino.h>
#else
#include <wProgram.h>
#endif

static const uint16_t PWM_FREQ = 50;          // 50 Hz
static const uint16_t PWM_PERIOD_US = 20000;  // 1 / 50 Hz
static const uint16_t PWM_RES = 16;
static const uint16_t PWM_MAX = 65535;



class servoESP32 {
  // Constants


public:

  int pwm_pin;
  uint16_t min_pulse_width;
  uint16_t max_pulse_width;

  // Constructor

  servoESP32(int attachTo)
    :  //
      pwm_pin(attachTo),
      servoAttached(true) {
  }

  servoESP32();





  void attach(const int PWMpin, uint16_t _min_pulse_width = 800, uint16_t _max_pulse_width = 2200);

  void attach(uint16_t _min_pulse_width = 800, uint16_t _max_pulse_width = 2200);

  void write(float angle);

  void write_mS(uint16_t pulse);



private:
bool servoAttached = false;
};

#endif