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


// oversamples selected analog input averages and decimates, returns structure with ADC value and voltage. (adc_pin, Vref, additional_bits)
analogData_t oversample_AI(const int adc_pin, const float Vref = 5.0, const int n = 4) {
  float samples_f = pow(4, static_cast<float>(n));
  int samples = static_cast<int>(samples_f + 0.5);

  adc_max = pow(2, n + 10);
  long dv = 0;
  for (byte avg = 0; avg < 10; avg++) {  // averaging loop
    for (int i = 0; i < samples; i++) {  // oversampling loop
      int newVal = analogRead(adc_pin);
      dv += newVal;
    }
  }

  dv = (dv / 10);
  dv = dv >> n;
  analogData_t returnVals = { dv, ((Vref / adc_max) * dv)+voltage_correction };
  return returnVals;
}