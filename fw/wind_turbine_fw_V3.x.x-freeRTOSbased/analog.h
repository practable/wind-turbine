#ifndef analog_h
#define analog_h

#if (ARDUINO >= 100)
#include <Arduino.h>
#else
#include <wProgram.h>
#endif

// not using this anymore as we never used the raw ADC output
typedef struct {
  int32_t adcVal;
  float voltage;
} analogData_t;

const float voltage_correction = 0.0;


class analog {
public:
  analog(const int _adc_pin, const float _Vref = 3.3)
    : adc_pin(_adc_pin),
      Vref(_Vref) {
  }


  float oversample(const int n = 4, const int averaging_samples = 5);

private:
  int adc_pin;
  float Vref;
};




#endif