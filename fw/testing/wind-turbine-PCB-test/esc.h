#pragma once

#include "globals.h"




void disable_esc() {
  digitalWrite(ESC_ENABLE_PIN, HIGH);  // disable fan
}

void enable_esc() {
  digitalWrite(ESC_ENABLE_PIN, LOW);
  // needs function to move throttle?
}



void setup_ESC() {
 // pinMode(ESC_SPEED_PPM_PIN, OUTPUT);
  esc.attach(ESC_SPEED_PPM_PIN, ESC_MIN_PULSE_WIDTH, ESC_MAX_PULSE_WIDTH);
  esc.write(0);
}