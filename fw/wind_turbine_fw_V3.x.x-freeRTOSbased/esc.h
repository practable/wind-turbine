#pragma once

//#include "globals.h"

#include "servoESP32.h"

#ifndef esc_h
#define esc_h

#if (ARDUINO >= 100)
#include <Arduino.h>
#else
#include <wProgram.h>
#endif


class ESC : public servoESP32 {
public:
  // constructor
  ESC(int attachTo)
    : servoESP32(attachTo) {
  }

  ESC();

  uint32_t motorMillis = 0;  // used for timing when motor was started for various timeout purposes
  uint32_t lastMotorCountTime_mS = 0;

  void throttle_reset();
  void disable_esc();
  void enable_esc();
  float estimate_rpm(float escVal = 0);
  void setup_ESC();
  void ESC_loop();

private:
};

#endif