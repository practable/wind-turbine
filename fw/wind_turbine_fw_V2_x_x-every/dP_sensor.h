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

#define dP_SENSE_RANGE 500   //Pa    // should be 125 or 500 for these sensors
#define dP_CURVE_SELECT LIN  //SQRT or LIN


// SPEED_OFFSETS found via experimentation and comparason of reported values from MCU with Anemometer
#define SPEED_CORRECTION_FACTOR 0.7238
#define SPEED_CORRECTION_OFFSET 0.1762

struct SDP816Config {
  float scale_factor;
  float offset;
};

constexpr SDP816Config SDP816_125_LIN = { 190.0f, 38.0f };
constexpr SDP816Config SDP816_500_LIN = { 750.0f, 150.0f };


constexpr SDP816Config SDP816_125_SQRT = { 133.0f, 0.0f };
constexpr SDP816Config SDP816_500_SQRT = { 525.0f, 0.0f };



#define DIFF_PRESSURE_OFFSET 0  // 0.94366

const float Vadc_max = 3.3;  // sensor is powered from 3.3v, Vdd is 3.3*0.9

// function to calculate dP using square root method

float calc_diff_pressure_SQRT(float voltage) {
  float dP_Pa;
  float scale_factor;
#if dP_SENSE_RANGE == 125
  scale_factor = SDP816_125_SQRT.scale_factor;
#elif dP_SENSE_RANGE == 500
  scale_factor = SDP816_500_SQRT.scale_factor;
#endif
  dP_Pa = ((voltage / Vadc_max) - 0.5) * (sq((voltage / (Vadc_max * 0.4)) - 1.25)) * float(scale_factor);  // this seems correct but isnt working great
  return dP_Pa + DIFF_PRESSURE_OFFSET;
}



// function to calculate dP using linear method

float calc_diff_pressure_LIN(float voltage) {
  float dP;
  float scale_factor;
  float lin_offset;
#if dP_SENSE_RANGE == 125
  scale_factor = SDP816_125_LIN.scale_factor;
  lin_offset = SDP816_125_LIN.offset;
#elif dP_SENSE_RANGE == 500
  scale_factor = SDP816_500_LIN.scale_factor;
  lin_offset = SDP816_500_LIN.offset;
#endif
 // Serial.print("SF: ");
 // Serial.println(scale_factor);
 // Serial.print("offset: ");
//  Serial.println(lin_offset);
  dP = (((float(scale_factor) * voltage) / Vadc_max) - lin_offset);
  return dP;
}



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
  return (velocity_m_s*SPEED_CORRECTION_FACTOR)+SPEED_CORRECTION_OFFSET;
}