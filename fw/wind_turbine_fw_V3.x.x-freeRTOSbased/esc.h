#pragma once

//#include "globals.h"



#ifndef esc_h
#define esc_h

#if (ARDUINO >= 100)
#include <Arduino.h>
#else
#include <wProgram.h>
#endif


class esc : public servoESP32 {
public:
  uint32_t motorMillis = 0;  // used for timing when motor was started for various timeout purposes
  esc esc();
  void throttle_reset();
  void disable_esc();
  void enable_esc();
  float estimate_rpm();
  void setup_ESC();
  void ESC_loop();
  private;
};

#endif