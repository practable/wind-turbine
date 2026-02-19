#pragma once

#include "globals.h"




void disable_fan() {
  digitalWrite(FAN_ENABLE_PIN, HIGH);  // disable fan
}

void enable_fan() {
  digitalWrite(FAN_ENABLE_PIN, LOW);
  // needs function to move throttle
}
