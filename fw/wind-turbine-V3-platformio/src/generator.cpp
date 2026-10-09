// #include "HardwareSerial.h"
// #pragma once

// #include "globals.h"

#include "generator.h"

// #define VOLTAGE_OFFSET -0.02

generator::generator(int gen_V_sense_pin, float Vref, int gen_pulse_pin, int load_pin, int cap_pin)
    : ai(gen_V_sense_pin, Vref), gen_freq_pin(gen_pulse_pin), load_enable_pin(load_pin), cap_enable_pin(cap_pin) {}

void generator::begin() {
    pinMode(cap_enable_pin, OUTPUT);
    pinMode(load_enable_pin, OUTPUT);
}

void generator::setup_pulse_counter() {
    pcnt_unit_config_t unit_config = {};
    unit_config.low_limit = -32768;
    unit_config.high_limit = 32767;

    ESP_ERROR_CHECK(pcnt_new_unit(&unit_config, &pcnt_unit));

    pcnt_chan_config_t chan_config = {};
    chan_config.edge_gpio_num = gen_freq_pin;
    chan_config.level_gpio_num = -1;

    ESP_ERROR_CHECK(pcnt_new_channel(pcnt_unit, &chan_config, &pcnt_channel));

    // Count rising edges
    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(pcnt_channel, PCNT_CHANNEL_EDGE_ACTION_INCREASE, PCNT_CHANNEL_EDGE_ACTION_HOLD)); // PCNT_CHANNEL_EDGE_ACTION_INCREASE, PCNT_CHANNEL_EDGE_ACTION_HOLD

    // Set glitch Filter
    pcnt_glitch_filter_config_t filter_config = {
        .max_glitch_ns = 10000,
    };
    ESP_ERROR_CHECK(pcnt_unit_set_glitch_filter(pcnt_unit, &filter_config));

    ESP_ERROR_CHECK(pcnt_unit_enable(pcnt_unit));
    ESP_ERROR_CHECK(pcnt_unit_clear_count(pcnt_unit));
    ESP_ERROR_CHECK(pcnt_unit_start(pcnt_unit));

    Serial.println("PCNT started");
}

float generator::get_frequency() {

    static int64_t last_time = 0;
    static float filtered_frequency = 0.0f;

    constexpr float alpha = 0.6f;

    int count = 0;

    // Read the counter
    ESP_ERROR_CHECK(pcnt_unit_get_count(pcnt_unit, &count));

    pulse_accumulator += count; // seperate accumulator to keep track of total pulses counted since last record

    // Get current time in microseconds
    int64_t now = esp_timer_get_time();

    // Calculate elapsed time since previous reading
    int64_t elapsed_us = now - last_time;

    // Clear counter ready for next measurement
    ESP_ERROR_CHECK(pcnt_unit_clear_count(pcnt_unit));

    // First call: establish the timestamp
    if (last_time == 0) {
        last_time = now;
        ESP_ERROR_CHECK(pcnt_unit_clear_count(pcnt_unit));
        return 0;
    }

    last_time = now;

    if (elapsed_us <= 0) {
        return filtered_frequency;
    }

    // frequency = pulses / seconds
    float frequency = ((float)count * 1000000.0f / (float)elapsed_us); // / 2.0f; // divide by 2 as we are counting both rising and falling edges NEW MOD 22/09/2026

    generator_frequency = frequency; // this here to fix accelleration function;

    // Exponential moving average
    filtered_frequency = alpha * frequency + (1.0f - alpha) * filtered_frequency;

    //  Serial.print("count=");
    //   Serial.print(count);
    //   Serial.print(" elapsed=");
    //  Serial.print(elapsed_us);
    //   Serial.print(" freq=");
    //   Serial.print(frequency);
    //   Serial.print(" filter=");
    //   Serial.println(filtered_frequency);

    return filtered_frequency;
    //  return frequency;
}

// New get frrequency (unconvinved)
/*
  static bool first_reading = true;
  static int64_t previous_time = 0;
  static int previous_count = 0;

  int current_count = 0;

  ESP_ERROR_CHECK(pcnt_unit_get_count(pcnt_unit, &current_count));

  const int64_t current_time = esp_timer_get_time();

  // First call: establish our reference point
  if (first_reading) {
    previous_count = current_count;
    previous_time = current_time;
    first_reading = false;
    return 0;
  }

  // Calculate elapsed time
  const int64_t elapsed_us = current_time - previous_time;

  // Calculate pulse difference, including PCNT rollover
  int pulse_count = current_count - previous_count;

  if (pulse_count < 0) {
    // Counter crossed from +32767 to -32768
    pulse_count += 65536;
  }

  // Update reference values for next call
  previous_count = current_count;
  previous_time = current_time;

  if (elapsed_us <= 0) {
    return 0;
  }

  // pulses / seconds
  const float frequency =
    (float)pulse_count * 1000000.0f / (float)elapsed_us;

  Serial.print("Count: ");
  Serial.print(pulse_count);

  Serial.print("  dt: ");
  Serial.print(elapsed_us);
  Serial.print(" us");

  Serial.print("  Frequency: ");
  Serial.print(frequency, 2);
  Serial.println(" Hz");

  return frequency;
*/

// less old get frequency()
/*
  static int64_t last_time = 0;

  int count = 0;

  // Read the counter
  ESP_ERROR_CHECK(pcnt_unit_get_count(pcnt_unit, &count));

  // Get current time in microseconds
  int64_t now = esp_timer_get_time();

  // Calculate elapsed time since previous reading
  int64_t elapsed_us = now - last_time;

  // Clear counter ready for next measurement
  ESP_ERROR_CHECK(
    pcnt_unit_clear_count(pcnt_unit));

  // First call: establish the timestamp
  if (last_time == 0) {
    last_time = now;
    return 0;
  }

  last_time = now;

  if (elapsed_us <= 0) {
    return 0;
  }

  // frequency = pulses / seconds
  float frequency =
    (float)count * 1000000.0f / (float)elapsed_us;

  Serial.print("Count: ");
  Serial.print(count);
  Serial.print("  Time: ");
  Serial.print(elapsed_us);
  Serial.print(" us  Frequency: ");
  Serial.println(frequency);

  return frequency;

*/

// Old get frequency function()
/*
  int count = 0;

  ESP_ERROR_CHECK(pcnt_unit_get_count(pcnt_unit, &count));

  Serial.print("Pulses counted in 1 second: ");
  Serial.println(count);
  pcnt_unit_clear_count(pcnt_unit);
  return count;
*/

void generator::enable_smoothing() {
    smooth_state = true;
    digitalWrite(cap_enable_pin, HIGH); // enable smoothing capacitor
}

void generator::disable_smoothing() {
    smooth_state = false;
    digitalWrite(cap_enable_pin, LOW); // enable smoothing capacitor
}

void generator::enable_load() {
    load_state = true;
    digitalWrite(load_enable_pin, LOW); // enable load
}

void generator::disable_load() {
    load_state = false;
    digitalWrite(load_enable_pin, HIGH); // enable load
}

float generator::calculate_accelleration() {
    uint32_t time_mS = millis();
    //  Serial.println(generator_frequency - last_frequency_Hz);
    //  Serial.println(float(time_mS - last_acc_calc_mS)/1000.0);
    accelleration_dHz_S = (generator_frequency - last_frequency_Hz) / (float(time_mS - last_acc_calc_mS) / 1000.0);
    last_frequency_Hz = generator_frequency;
    last_acc_calc_mS = time_mS;
    // Serial.println(accelleration_dHz_S);
    return accelleration_dHz_S;
}

uint32_t generator::get_pulse_accumulator() { return pulse_accumulator; }

void generator::reset_pulse_accumulator() { pulse_accumulator = 0; }

// #define TURBINE_SPEED_WARNING_HZ 4000
// #define TURBINE_SPEED_MAX_HZ 4500

// #define GENERATOR_V_WARNING 3.0
// #define GENERATOR_V_MAX 3.5

uint32_t lastMessage_mS = 0;
#define MESSAGE_DELAY_mS 500

typedef enum {
    NO_WARNING = 0b0000, // Initial State  (not used atm)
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
int16_t generator::speed_limiter(float gen_frequency) {
    int16_t warn_level = 0;
    if (gen_frequency > TURBINE_SPEED_MAX_HZ) { // the the generator frequency is greater than the max limit
                                                // esc.set_throttle_target(0);
                                                // esc.esc_brake();                              // stop the ESC now
        speedWarn |= WARN_MSG;                  // set bit to alert that warning message should be sent
        warn_level = 1;
    } else {
        speedWarn &= ~WARN_MSG; // else if speed is below max, clear bit  (could this be clearing it too quickly if message is not sent on first loop?)
    }

    if (gen_frequency > TURBINE_SPEED_WARNING_HZ) { // same but for INFO message
        speedWarn |= INFO_MSG;
    } else {
        speedWarn &= ~INFO_MSG;
    }

    // -- this whole thing could be removed?
    if (((speedWarn & WARN_MSG) == 0) && ((speedWarn & INFO_MSG) == 0)) { // neither bit has been set so
        lastSpeedWarn_mS = 0;                                             // reset timer so message triggers instantly on next trigger conditions
        lastSpeedInfo_mS = 0;
    }
    // ---- ?

    if ((speedWarn & WARN_MSG) && ((speedWarn & WARN_TIMEOUT) == 0)) { // if warning bit has been set, but timeout has not
                                                                       //  json_error_two_data("WARNING", "Turbine Overspeed! Fan Stopping", "limit", TURBINE_SPEED_MAX_HZ, "actual", gen_frequency);
        gen_error.json_error_type_2_data("WARNING", "Turbine speed limit reached. Fan Stopping", "speed", "limit", TURBINE_SPEED_MAX_HZ, "actual", gen_frequency);
        speedWarn |= WARN_TIMEOUT;   // set timeout bit
        lastSpeedWarn_mS = millis(); // record message time   (Maybe this just needs 2 independent timers)
    }
    if ((speedWarn & INFO_MSG) && ((speedWarn & INFO_TIMEOUT) == 0)) {
        // json_error_two_data("INFO", "Turbine Speed Approaching Cutoff Limit", "limit", TURBINE_SPEED_MAX_HZ, "actual", gen_frequency);
        gen_error.json_error_type_2_data("INFO", "Turbine Speed Approaching Cutoff Limit", "speed", "limit", TURBINE_SPEED_MAX_HZ, "actual", gen_frequency);
        lastSpeedInfo_mS = millis();
        speedWarn |= INFO_TIMEOUT;
    }

    if (speedWarn & WARN_TIMEOUT) { // if timeout has been set
        if (millis() - lastSpeedWarn_mS >= MESSAGE_DELAY_mS) {
            speedWarn &= ~WARN_TIMEOUT; // unset after some fixed delay so message can print again
        }
    }

    if (speedWarn & INFO_TIMEOUT) {
        if (millis() - lastSpeedInfo_mS >= MESSAGE_DELAY_mS) {
            speedWarn &= ~INFO_TIMEOUT;
        }
    }
    return warn_level;
}

warnState_t voltWarn;
uint32_t lastVoltWarn_mS = 0;
uint32_t lastVoltInfo_mS = 0;

int16_t generator::voltage_limiter(float gen_voltage) {
    int16_t warn_level = 0;
    if (gen_voltage > GENERATOR_V_MAX) {
        // esc.set_throttle_target(0);
        // esc.esc_brake();
        voltWarn |= WARN_MSG;
        warn_level = 1;
    } else {
        voltWarn &= ~WARN_MSG;
    }

    if (gen_voltage > GENERATOR_V_WARNING) {
        voltWarn |= INFO_MSG;
    } else {
        voltWarn &= ~INFO_MSG;
    }

    // ---- could be removed??
    if (((voltWarn & WARN_MSG) == 0) && ((voltWarn & INFO_MSG) == 0)) { // neither bit has been set so
        lastVoltWarn_mS = 0;                                            // reset this so message triggers instantly on next time
        lastVoltInfo_mS = 0;
        //  return;
    }
    //----?

    if ((voltWarn & WARN_MSG) && ((voltWarn & WARN_TIMEOUT) == 0)) {
        // json_error_two_data("WARNING", "Generator Overvoltage! Fan Stopping", "limit", GENERATOR_V_MAX, "actual", gen_voltage);
        gen_error.json_error_type_2_data("WARNING", "Generator voltage limit reached. Fan Stopping", "voltage", "limit", GENERATOR_V_MAX, "actual", gen_voltage);
        voltWarn |= WARN_TIMEOUT;
        lastVoltWarn_mS = millis();
    }
    if ((voltWarn & INFO_MSG) && ((voltWarn & INFO_TIMEOUT) == 0)) {
        // json_error_two_data("INFO", "Generator Voltage Approaching Cutoff Limit", "limit", GENERATOR_V_MAX, "actual", gen_voltage);
        gen_error.json_error_type_2_data("INFO", "Generator Voltage Approaching Cutoff Limit", "voltage", "limit", GENERATOR_V_MAX, "actual", gen_voltage);
        lastVoltInfo_mS = millis();
        voltWarn |= INFO_TIMEOUT;
    }
    if (voltWarn & WARN_TIMEOUT) {
        if (millis() - lastVoltWarn_mS >= MESSAGE_DELAY_mS) {
            voltWarn &= ~WARN_TIMEOUT; // found silly typo error here doing the operation on the wrong variables
        }
    }
    if (voltWarn & INFO_TIMEOUT) {
        if (millis() - lastVoltInfo_mS >= MESSAGE_DELAY_mS) {
            voltWarn &= ~INFO_TIMEOUT;
        }
    }
    return warn_level;
}

warnState_t accWarn;
uint32_t lastAccInfo_mS = 0;
uint32_t lastAccWarn_mS = 0;

int16_t generator::accelleration_limiter(float turbine_accelleration) {
    int16_t warn_level = 0;
    if (turbine_accelleration > TURBINE_ACC_MAX_dHZ_S) {
        // esc.set_throttle_target(0);
        // esc.esc_brake();
        accWarn |= WARN_MSG;
        warn_level = 1;
    } else {
        accWarn &= ~WARN_MSG;
    }

    if (turbine_accelleration > TURBINE_ACC_WARNING_dHZ_S) {
        accWarn |= INFO_MSG;
    } else {
        accWarn &= ~INFO_MSG;
    }

    /// ----should this remain??
    if (((accWarn & WARN_MSG) == 0) && ((accWarn & INFO_MSG) == 0)) { // neither bit has been set so
        lastAccInfo_mS = 0;
        lastAccWarn_mS = 0; // reset this so message triggers instantly on next time
                            //  return;
    }
    // ---- ??

    // Serial.println(accWarn);
    // Serial.println(accWarn & WARN_MSG);
    // Serial.println(accWarn & WARN_TIMEOUT);
    if ((accWarn & WARN_MSG) && ((accWarn & WARN_TIMEOUT) == 0)) {
        // json_error_two_data("WARNING", "Turbine Accelleration Limit Surpassed! Fan Stopping", "limit", TURBINE_ACC_MAX_dHZ_S, "actual", turbine_accelleration);
        gen_error.json_error_type_2_data("WARNING", "Turbine acceleration limit reached. Fan Stopping", "acceleration", "limit", TURBINE_ACC_MAX_dHZ_S, "actual", turbine_accelleration);
        accWarn |= WARN_TIMEOUT;
        lastAccWarn_mS = millis();
    }

    if ((accWarn & INFO_MSG) && ((accWarn & INFO_TIMEOUT) == 0)) {
        // json_error_two_data("INFO", "Turbine Accelleration Approaching Cutoff Limit", "limit", TURBINE_ACC_MAX_dHZ_S, "actual", turbine_accelleration);
        gen_error.json_error_type_2_data("INFO", "Turbine Acceleration Approaching Cutoff Limit", "acceleration", "limit", TURBINE_ACC_MAX_dHZ_S, "actual", turbine_accelleration);
        lastAccInfo_mS = millis();
        accWarn |= INFO_TIMEOUT;
    }
    if (accWarn & WARN_TIMEOUT) {
        if (millis() - lastAccWarn_mS >= MESSAGE_DELAY_mS) {
            accWarn &= ~WARN_TIMEOUT;
        }
    }
    if (accWarn & INFO_TIMEOUT) {
        if (millis() - lastAccInfo_mS >= MESSAGE_DELAY_mS) {
            accWarn &= ~INFO_TIMEOUT;
        }
    }
    return warn_level;
}

// oversamples selected analog input averages and decimates, returns structure with ADC value and voltage. (adc_pin, Vref, additional_bits)
float generator::sample_generator(const int n, const int averaging_samples) {
    float analogVal = ai.oversample();
    return analogVal;
}
