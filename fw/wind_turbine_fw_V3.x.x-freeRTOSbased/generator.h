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

#include "analog.h"

#include "jsonError.h"
#include "driver/pulse_cnt.h"
#include "esp_timer.h"


//#include "HardwareSerial.h"  // <- Y who knows?
//#pragma once

//#include "globals.h"
//#include "esc.h"

//#define VOLTAGE_OFFSET -0.02




const float LOW_LEVEL_INDICATOR = 0.8;
const float MID_LEVEL_INDICATOR = 1.5;
const float HIGH_LEVEL_INDICATOR = 2.0;


#define TURBINE_SPEED_WARNING_HZ 32.0
#define TURBINE_SPEED_MAX_HZ 38.0

#define GENERATOR_V_WARNING 1.8
#define GENERATOR_V_MAX 2.08

#define TURBINE_ACC_WARNING_dHZ_S 10.0
#define TURBINE_ACC_MAX_dHZ_S 16.0

const float ADC_MAX_V = 3.3;


class generator {

public:


  generator(int gen_V_sense_pin, float Vref, int gen_pulse_pin, int load_pin, int cap_pin);

  void begin();

  analog ai;

  void setup_pulse_counter();

  bool smooth_state = false;
  bool load_state = false;


  float accelleration_dHz_S;
  float generator_frequency;
  float last_frequency_Hz;

  uint32_t last_acc_calc_mS;

  float get_frequency();

  void enable_smoothing();

  void disable_smoothing();

  void enable_load();

  void disable_load();



  void led_handler(int ledNum, bool ledState);

  void led_indication_handler(float voltage);



  void calculate_frequency();  // DEPRECIATED IN RTOS (uses hardware counter and get_frequency())



  float calculate_accelleration();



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
  // returns 1 if ESC should stop now
  int16_t speed_limiter(float gen_frequency);




  warnState_t voltWarn;
  uint32_t lastVoltWarn_mS = 0;
  uint32_t lastVoltInfo_mS = 0;

  int16_t voltage_limiter(float gen_voltage);


  warnState_t accWarn;
  uint32_t lastAccInfo_mS = 0;
  uint32_t lastAccWarn_mS = 0;

  int16_t accelleration_limiter(float turbine_accelleration);


  // oversamples selected analog input averages and decimates, returns structure with ADC value and voltage. (adc_pin, Vref, additional_bits)
  float sample_generator(const int n = 4, const int averaging_samples = 5);

private:



  pcnt_unit_handle_t pcnt_unit = NULL;
  pcnt_channel_handle_t pcnt_channel = NULL;

  // int gen_V_pin; -> now passed direct to analog object
  int gen_freq_pin;
  int load_enable_pin;
  int cap_enable_pin;




  float adc_max = ADC_MAX_V;

  jsonError gen_error;
};


#endif