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
protected:
  int pwm_pin;
  bool servoAttached = false;

public:


  uint16_t min_pulse_width;
  uint16_t max_pulse_width;

  float servoTarget = 0.0;
  float currentPos = 0.0;

  // Constructor

  servoESP32(int attachTo)
    :  //
      pwm_pin(attachTo),
      servoAttached(true) {
  }

  servoESP32();





  void attach(const int PWMpin, uint16_t _min_pulse_width = 800, uint16_t _max_pulse_width = 2200);

  void attach(uint16_t _min_pulse_width = 800, uint16_t _max_pulse_width = 2200);

  // Set speed of servo_update()
  void set_speed(uint8_t new_speed = 1);


  bool is_attached();



  void write_mS(uint16_t pulse);

  void set_position(float angle);  // Sets target and moves directly to position

  void set_target(float angle);  // set a target for servo position, then use servo_update to drive towards target at definitive rate

  float get_target();

  float get_position();


  void set_update_delay(uint32_t newDelay);

  int8_t servo_update();  // returns 1 when active, 0 when target reached



private:
  void write(float angle);  // write new position to servo (0-180 deg)
  uint32_t update_delay_uS = 4;
  uint32_t last_update_uS = 0;
  uint8_t speedDivisor = 1;
};

#endif