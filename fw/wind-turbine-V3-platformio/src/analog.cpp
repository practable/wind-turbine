

#include "analog.h"


float analog::oversample(const int n, const int averaging_samples) {
  float samples_f = pow(4, static_cast<float>(n));
  int samples = static_cast<int>(samples_f + 0.5);

  int adc_max = pow(2, n + 10);
  long dv = 0;
  for (byte avg = 0; avg < averaging_samples; avg++) {  // averaging loop
    for (int i = 0; i < samples; i++) {                 // oversampling loop
      int newVal = analogRead(adc_pin);
      dv += newVal;
    }
  }

  dv = (dv / averaging_samples);
  dv = dv >> n;
  //analogData_t returnVals = { dv, ((Vref / adc_max) * dv) + voltage_correction };
  return ((Vref / adc_max) * dv) + voltage_correction;
}
