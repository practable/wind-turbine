#pragma once

#include "globals.h"


void enable_smoothing() {
  digitalWrite(CAP_ENABLE_PIN, LOW);  // enable smoothing capacitor
}

void disable_smoothing(){
   digitalWrite(CAP_ENABLE_PIN, HIGH);  // enable smoothing capacitor
}

void enable_load() {
  digitalWrite(LOAD_ENABLE_PIN, LOW);  // enable load
}

void disable_load(){
    digitalWrite(LOAD_ENABLE_PIN, HIGH);  // enable load
}