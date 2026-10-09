

#include "dP_sensor.h"

float dP_sensor::sample_sensor_V() { return ai.oversample(); }

float dP_sensor::calc_diff_pressure_SQRT(float voltage) {
    float dP_Pa;
    float scale_factor;
#if dP_SENSE_RANGE == 125
    scale_factor = SDP816_125_SQRT.scale_factor;
#elif dP_SENSE_RANGE == 500
    scale_factor = SDP816_500_SQRT.scale_factor;
#endif
    dP_Pa = ((voltage / Vadc_max) - 0.5) * (sq((voltage / (Vadc_max * 0.4)) - 1.25)) * float(scale_factor); // this seems correct but isnt working great
    return dP_Pa + DIFF_PRESSURE_OFFSET;
}

// function to calculate dP using linear method

float dP_sensor::calc_diff_pressure_LIN(float voltage) {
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
    // function to reduce precision of result
    // this didnt work at all
    //   int32_t dP_int = (int32_t)(dP * 100.0f); // multiply by 100 to keep two decimal places
    //   dP = (float)dP_int / 100.0f;

    return dP;
}

float dP_sensor::deg_to_kelvin(float temp_degC) {
    float kelvin;
    kelvin = temp_degC + 273.15;
    return kelvin;
}

// --- Fast exp approximation (good enough for embedded) ---
inline float dP_sensor::fastExp(float x) {
    // 1 + x + x^2/2 + x^3/6  (3rd-order Taylor)
    float x2 = x * x;
    return 1.0f + x + 0.5f * x2 + (x2 * x) * 0.1666667f;
}

// --- Function ---
float dP_sensor::calculate_air_density(float pressure_Pa, float temp_degC, float humidity_pc) {
    float T = temp_degC + AIR_KELVIN_OFFSET;
    float RH = humidity_pc * 0.01f;

    // Compute exponent term
    float x = (AIR_PSAT_B * temp_degC) / (temp_degC + AIR_PSAT_C);

    // Approximate saturation vapor pressure
    float Psat = AIR_PSAT_A * fastExp(x);

// Final density
#if defined(USE_FIXED_AIR_DENSITY) && USE_FIXED_AIR_DENSITY == 1
    return FALLOVER_AIR_DENSITY;
#else
    return (pressure_Pa / AIR_RD - AIR_VAPOR_COEFF * RH * Psat) / T;
#endif
}

float dP_sensor::calculate_airspeed(float dP, float density) {
    float velocity_m_s;
    velocity_m_s = sqrtf((2.0f * dP) / density); // this needs a squareroot
    return (velocity_m_s * SPEED_CORRECTION_FACTOR) + SPEED_CORRECTION_OFFSET;
}