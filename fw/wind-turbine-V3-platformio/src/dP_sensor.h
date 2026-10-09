/* Senserion Differential Pressure Sensor

// Analog Input, must be converted to voltage then function applied to get differential pressure.
// Need additional function to turn this into an airspeed

Imogen Wren 03/04/26

Senserion sensor has 2 output curves:
- Linear
- Square Root

For this purpose square root is likely better as greater resolution at lower dP values and full bidirectional sensing

-> Scratch that we used linear!

Senserion SDP816-125Pa or SDP816-500Pa PinOut  (from back)

|      |     |     |   1 |
|[AOUT]|[GND]|[VDD]|[OCS]|




*/

#pragma once

#include "analog.h"
#include <math.h>

#ifndef dP_sensor_h
#define dP_sensor_h

#if (ARDUINO >= 100)
#include <Arduino.h>
#else
#include <wProgram.h>
#endif
#define USE_FIXED_AIR_DENSITY 0 // 1 = use fixed air density, 0 = calculate air density from temp and humidity

#define dP_SENSE_RANGE 125  // Pa    // should be 125 or 500 for these sensors
#define dP_CURVE_SELECT LIN // SQRT or LIN

// SPEED_OFFSETS found via experimentation and comparason of reported values from MCU with Anemometer
#define SPEED_CORRECTION_FACTOR 0.7238
#define SPEED_CORRECTION_OFFSET 0.1762

#define SPEC_GAS_CONST_DRY_AIR_J_KgK 287.058
#define SPEC_GAS_CONST_WATER_VAPOUR_J_KgK 461.495
// --- Constants ---
#define AIR_RD 287.05f // J/(kg·K)
#define AIR_KELVIN_OFFSET 273.15f
#define AIR_VAPOR_COEFF 0.001608f // (1/Rd - 1/Rv)

// Fast saturation vapor pressure approximation constants
#define AIR_PSAT_A 610.94f
#define AIR_PSAT_B 17.625f
#define AIR_PSAT_C 243.04f

struct SDP816Config {
    float scale_factor;
    float offset;
};

typedef struct {
    float diff_pressure;
    float air_density;
    float airspeed;
} dP_sensor_t;

constexpr SDP816Config SDP816_125_LIN = {190.0f, 38.0f};
constexpr SDP816Config SDP816_500_LIN = {750.0f, 150.0f};

constexpr SDP816Config SDP816_125_SQRT = {133.0f, 0.0f};
constexpr SDP816Config SDP816_500_SQRT = {525.0f, 0.0f};

#define DIFF_PRESSURE_OFFSET 0 // 0.94366

const float Vadc_max = 3.3; // sensor is powered from 3.3v, Vdd is 3.3*0.9

// function to calculate dP using square root method

class dP_sensor {

  public:
    dP_sensor(const int sensePin, const float adc_max = 3.3) : ai(sensePin, adc_max) {}

    float sample_sensor_V(); // use to get voltage from direct analog input

    const float FALLOVER_AIR_DENSITY = 1.176; // fallover value if sensor is not available

    float calc_diff_pressure_SQRT(float voltage);
    float calc_diff_pressure_LIN(float voltage);
    float deg_to_kelvin(float temp_degC);
    float calculate_air_density(float pressure_Pa, float temp_degC, float humidity_pc);
    float calculate_airspeed(float dP, float density);

  private:
    static inline float fastExp(float x);
    analog ai;
};

#endif

/*
float calculate_air_density(float pressure_Pa, float temp_degC, float humidity) {
  float density;
  float temp_K;
  float Pd;  // partial pressure dry air
  float Pv;   // partial pressure water vapour
  temp_K = deg_to_kelvin(temp_degC);


  density = (1.0/temp_K)*((pressure_Pa/SPEC_GAS_CONST_DRY_AIR_J_KgK)-(0.001608*(humidity/100)*))
  //density = 1.2250;
  return density;
}
*/
