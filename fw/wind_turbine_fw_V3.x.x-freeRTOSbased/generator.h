/*   generator.h

    an object to manage all the dataflow and control of the generator subsystem

    Controls (inputs)
    - Smoothing Cap Switch
    - Dummy Load Switch

    Data (outputs)
    - Generator Frequency
    - Generator Voltage

    Limiters -> Use data gathered above to impose hardware limits, warn user of approaching limits and shut off hardware if limits exceeded
    - Accelleration
    - Voltage
    - Speed

*/

#ifndef generator_h
#define generator_h

#if (ARDUINO >= 100)
#include <Arduino.h>
#else
#include <wProgram.h>
#endif


#include "HardwareSerial.h"   // <- Y who knows?
#pragma once

#include "globals.h"
//#include "esc.h"

//#define VOLTAGE_OFFSET -0.02

class generator {
  public:

  private:



void enable_smoothing() ;

void disable_smoothing();

void enable_load();

void disable_load();



void led_handler(int ledNum, bool ledState);

void led_indication_handler(float voltage);



void calculate_frequency();



void calculate_accelleration();



//#define TURBINE_SPEED_WARNING_HZ 4000
//#define TURBINE_SPEED_MAX_HZ 4500

//#define GENERATOR_V_WARNING 3.0
//#define GENERATOR_V_MAX 3.5

uint32_t lastMessage_mS = 0;
#define MESSAGE_DELAY_mS 500

typedef enum {
  NO_WARNING = 0b0000,  // Initial State  (not used atm)
  INFO_MSG = 0b0001,
  WARN_MSG = 0b0010,
  INFO_TIMEOUT = 0b0100,
  WARN_TIMEOUT = 0b1000
} warnFlags_t;

typedef uint8_t warnState_t;


warnState_t speedWarn;
uint32_t lastSpeedInfo_mS = 0;
uint32_t lastSpeedWarn_mS = 0;


// this looks complicated but its intent is just that both warning messages can fire once, before some fixed timeout
void speed_limiter(float gen_frequency);




warnState_t voltWarn;
uint32_t lastVoltWarn_mS = 0;
uint32_t lastVoltInfo_mS = 0;

void voltage_limiter(float gen_voltage);


warnState_t accWarn;
uint32_t lastAccInfo_mS = 0;
uint32_t lastAccWarn_mS = 0;

void accelleration_limiter(float turbine_accelleration);


// oversamples selected analog input averages and decimates, returns structure with ADC value and voltage. (adc_pin, Vref, additional_bits)
analogData_t oversample_AI(const int adc_pin, const float Vref = 5.0, const int n = 4, const int averaging_samples = 5);



void isr();


#endif