/*   Child of servoESP32 to control drone style Electronic Speed Controller


- includes enable/disable option using MOSFET




*/

// #pragma once

// #include "globals.h"

#include "practable-core/limits.h"
#include "servoESP32.h"

#ifndef esc_h
#define esc_h

#if (ARDUINO >= 100)
#include <Arduino.h>
#else
#include <wProgram.h>
#endif

// #define FAN_TIMEOUT_S 300  // 5 mins
// #define ESC_TIMEOUT_S 7200 // 2 hours

// #define FAN_SPEED_MAX 180
// #define FAN_BUMP_SPEED 60

#define ESC_UPPER_LIMIT FAN_SPEED_MAX //
#define ESC_LOWER_LIMIT 0
#define THROTTLE_BUMP_SPEED FAN_BUMP_SPEED

typedef enum {
    ESC_INIT, // Initial State  (not used atm)
    ESC_DISABLED,
    ESC_ENABLED,
    ESC_START,
    ESC_RAMP,
    ESC_RUNNING,
    ESC_BUMP,
    ESC_STOPPING,
    ESC_TIMEOUT,
    ESC_ALARM,
    ESC_STOPPED
} escStatus_t;

class ESC {
  public:
    // constructor
    ESC(int attachTo) : throttle_ppm_pin(attachTo) {}

    ESC(int attachTo, int enablePin) : throttle_ppm_pin(attachTo), enable_pin(enablePin) {
        pinMode(enable_pin, OUTPUT);
        digitalWrite(enable_pin, HIGH);
    }

    ESC();

    static const char esc_stateNames[11][12];

    escStatus_t escStatus = ESC_INIT;

    int throttle_ppm_pin;
    int enable_pin;

    int16_t throttleBumpSpeed = THROTTLE_BUMP_SPEED;

    void setup_ESC(int speed_ppm_pin, int min_pulse = 800, int max_pulse = 2200);
    void setup_ESC();

    void set_throttle_target(uint16_t new_throttle_target = 0);

    void set_throttle(uint16_t new_throttle_target = 0);

    int16_t get_current_throttle();

    int16_t get_throttle_target();

    void start_bump();

    void esc_brake();

    void esc_alarm();

    void throttle_reset();
    void disable_esc();
    void enable_esc();
    escStatus_t get_status();
    float estimate_rpm(float escVal = 0);

    escStatus_t ESC_loop();

  private:
    servoESP32 servo; // generates PPM control signal
    int16_t currentThrottle = 0;
    int16_t targetThrottle = 0;
    uint32_t esc_active_time_mS; // Used for safety and power saving purposes
    uint32_t motorMillis = 0;    //                    // periodic accumulator to record total time throttle has been active
    uint32_t lastMotorCountTime_mS = 0;
    bool ESC_disabled = false;
    const uint32_t fan_timeout_S = FAN_TIMEOUT_S;
    const uint32_t esc_timeout_S = ESC_TIMEOUT_S;
    const uint16_t throttle_max = ESC_UPPER_LIMIT;
    const uint16_t throttle_min = ESC_LOWER_LIMIT;
};

#endif