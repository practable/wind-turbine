/* Senserion Differential Pressure Sensor

// Analog Input, must be converted to voltage then function applied to get differential pressure.
// Need additional function to turn this into an airspeed

Imogen Wren 03/04/26

Senserion sensor has 2 output curves:
- Linear
- Square Root

For this purpose square root is likely better as greater resolution at lower dP values and full bidirectional sensing
*/

#pragma once

#include <math.h>

#define dP_SENSE_RANGE 125    //Pa    // should be 125 or 500 for these sensors
#define dP_CURVE_SELECT SQRT  //SQRT or LIN


// do not modify -> from datasheet for senserion SPD816 sensor
#define LIN_OFFSET_500Pa 150.0
#define LIN_OFFSET_125Pa 38.0

#if dP_CURVE_SELECT == SQRT
#define SCALE_FACTOR_500Pa 525
#define SCALE_FACTOR_125Pa 133
#elif dP_CURVE_SELECT == LIN
#define SCALE_FACTOR_500Pa 750
#define SCALE_FACTOR_125Pa 190
#endif


#if dP_SENSE_RANGE == 125
const int scale_factor = SCALE_FACTOR_125Pa;
const float lin_offset = LIN_OFFSET_500Pa;
#elif dP_SENSE_RANGE == 500
const int scale_factor = SCALE_FACTOR_500Pa;
const float lin_offset = LIN_OFFSET_500Pa;
#endif

#define DIFF_PRESSURE_OFFSET   0.0//  0.94366

const float Vadc_max = 5.0;

// function to calculate dP using square root method
#if dP_CURVE_SELECT == SQRT
float calc_diff_pressure_SQRT(float voltage) {
  float dP_Pa;
  // Serial.print("scale_factor: ");
  //  Serial.println(scale_factor);
  dP_Pa = ((voltage / Vadc_max) - 0.5) * (sq((voltage / (Vadc_max * 0.4)) - 1.25)) * float(scale_factor);  // this seems correct but isnt working great
  return dP_Pa + DIFF_PRESSURE_OFFSET;
}
#endif


// function to calculate dP using linear method
#if dP_CURVE_SELECT == LIN
float calc_diff_pressure_LIN(float voltage) {
  float dP;
  dP = ((float(scale_factor) * voltage) / Vadc_max) - lin_offset;
  return dP;
}
#endif


float deg_to_kelvin(float temp_degC) {
  float kelvin;
  kelvin = temp_degC + 273.15;
  return kelvin;
}

#define SPEC_GAS_CONST_DRY_AIR_J_KgK 287.058
#define SPEC_GAS_CONST_WATER_VAPOUR_J_KgK 461.495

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
// --- Constants ---
#define AIR_RD 287.05f  // J/(kg·K)
#define AIR_KELVIN_OFFSET 273.15f
#define AIR_VAPOR_COEFF 0.001608f  // (1/Rd - 1/Rv)

// Fast saturation vapor pressure approximation constants
#define AIR_PSAT_A 610.94f
#define AIR_PSAT_B 17.625f
#define AIR_PSAT_C 243.04f

// --- Fast exp approximation (good enough for embedded) ---
static inline float fastExp(float x) {
  // 1 + x + x^2/2 + x^3/6  (3rd-order Taylor)
  float x2 = x * x;
  return 1.0f + x + 0.5f * x2 + (x2 * x) * 0.1666667f;
}

const float FALLOVER_AIR_DENSITY = 1.176;  // fallover value if sensor is not available

// --- Function ---
float calculate_air_density(float pressure_Pa, float temp_degC, float humidity_pc) {
  float T = temp_degC + AIR_KELVIN_OFFSET;
  float RH = humidity_pc * 0.01f;

  // Compute exponent term
  float x = (AIR_PSAT_B * temp_degC) / (temp_degC + AIR_PSAT_C);

  // Approximate saturation vapor pressure
  float Psat = AIR_PSAT_A * fastExp(x);

  // Final density
  return (pressure_Pa / AIR_RD - AIR_VAPOR_COEFF * RH * Psat) / T;
}



float calculate_airspeed(float dP, float density) {
  float velocity_m_s;
  velocity_m_s = sqrtf((2.0f * dP) / density);  // this needs a squareroot
  return velocity_m_s;
}