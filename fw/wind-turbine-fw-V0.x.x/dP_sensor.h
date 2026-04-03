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

#define dP_SENSE_RANGE 500    //Pa    // should be 125 or 500 for these sensors
#define dP_CURVE_SELECT SQRT  //SQRT or LIN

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



const float Vadc_max = 5.0;

// function to calculate dP using square root method
#if dP_CURVE_SELECT == SQRT
float calc_diff_pressure_SQRT(float voltage) {
  float dP;
  dP = ((voltage / Vadc_max) - 0.5) * (sq((voltage / (Vadc_max * 0.4)) - 1.25)) * float(scale_factor);
  return dP;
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

#define SPECIFIC_GAS_CONST_AIR_J_PER_Kg_K 287.0

float calculate_air_density(float pressure_Pa, float temp_K, float gas_const = SPECIFIC_GAS_CONST_AIR_J_PER_Kg_K) {
  float density;
  density = pressure_Pa / (gas_const * temp_K);
  return density;
}


float calculate_airspeed(float dP, float density) {
  float velocity_m_s;
  velocity_m_s = ((2.0 * dP) / density);
  return velocity_m_s;
}