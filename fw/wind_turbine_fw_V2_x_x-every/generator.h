#include "HardwareSerial.h"
#pragma once

#include "globals.h"
//#include "esc.h"

//#define VOLTAGE_OFFSET -0.02

void enable_smoothing() {
  smooth_state = true;
  digitalWrite(CAP_ENABLE_PIN, HIGH);  // enable smoothing capacitor
}

void disable_smoothing() {
  smooth_state = false;
  digitalWrite(CAP_ENABLE_PIN, LOW);  // enable smoothing capacitor
}

void enable_load() {
  load_state = true;
  digitalWrite(LOAD_ENABLE_PIN, LOW);  // enable load
}

void disable_load() {
  load_state = false;
  digitalWrite(LOAD_ENABLE_PIN, HIGH);  // enable load
}



void led_handler(int ledNum, bool ledState) {
  if (ledState) {
    LEDS[ledNum].turnOn();
  } else {
    LEDS[ledNum].turnOff();
  }
}

void led_indication_handler(float voltage) {
  uint8_t ledState = 0b0;
  if (voltage < LOW_LEVEL_INDICATOR) {
    ledState = 0b00000000;
  } else {
    if (voltage >= LOW_LEVEL_INDICATOR) {
      ledState = ledState | 0b00000001;
    }
    if (voltage >= MID_LEVEL_INDICATOR) {
      ledState = ledState | 0b00000010;
    }
    if (voltage >= HIGH_LEVEL_INDICATOR) {
      ledState = ledState | 0b00000100;
    }
  }
  led_handler(LED_GREEN, ledState & 0b00000001);
  led_handler(LED_YELLOW, ledState & 0b00000010);
  led_handler(LED_RED, ledState & 0b00000100);
}



void calculate_frequency() {
  noInterrupts();
  uint32_t _duration = duration;  // need to buffer to avoid glitches
  uint16_t _pulsecount = pulsecount;
  duration = 0;
  pulsecount = 0;
  // have_detected = false;
  interrupts();
  float single_duration = float(_duration) / (float(_pulsecount));
  generator_frequency = float(1e6) / float(single_duration);  //float(_duration);
                                                              //generator_frequency *= _pulsecount;
  // Serial.print("freq: ");
  //  Serial.print(generator_frequency);
  //  Serial.print(" duration: ");
  //  Serial.print(_duration);
  //  Serial.print(" single duration: ");
  //  Serial.print(single_duration);
  //  Serial.print(" pulse: ");
  //  Serial.println(_pulsecount);
}



void calculate_accelleration() {
  uint32_t time_mS = millis();
  accelleration_dHz_S = (generator_frequency - last_frequency_Hz) / ((time_mS - last_acc_calc_mS) / 1000);
  last_frequency_Hz = generator_frequency;
  last_acc_calc_mS = time_mS;
}



//#define TURBINE_SPEED_WARNING_HZ 4000
//#define TURBINE_SPEED_MAX_HZ 4500

//#define GENERATOR_V_WARNING 3.0
//#define GENERATOR_V_MAX 3.5

uint32_t lastMessage_mS = 0;
#define MESSAGE_DELAY_mS 500



void speed_limiter(float gen_frequency) {
  bool print_info = false;
  bool print_warning = false;
  if (gen_frequency > TURBINE_SPEED_MAX_HZ) {
    stop_ESC();
    print_warning = true;
  } else if (gen_frequency > TURBINE_SPEED_WARNING_HZ) {
    print_info = true;
  } else {
    lastMessage_mS = 0;  // reset this so message triggers instantly on next time
    print_info = false;
    print_warning = false;
    return;
  }
  if (print_warning) {
    if (millis() - lastMessage_mS >= MESSAGE_DELAY_mS) {
      json_error_two_data("WARNING", "Turbine Overspeed! Fan Stopping", "limit", TURBINE_SPEED_MAX_HZ, "actual", gen_frequency);
      lastMessage_mS = millis();
    }
  } else if (print_info) {
    if (millis() - lastMessage_mS >= MESSAGE_DELAY_mS) {
      json_error_two_data("INFO", "Turbine Speed Approaching Cutoff Limit", "limit", TURBINE_SPEED_MAX_HZ, "actual", gen_frequency);
      lastMessage_mS = millis();
    }
  }
}




void voltage_limiter(float gen_voltage) {
  bool print_info = false;
  bool print_warning = false;
  if (gen_voltage > GENERATOR_V_MAX) {
    stop_ESC();
    print_warning = true;
  } else if (gen_voltage > GENERATOR_V_WARNING) {
    print_info = true;
  } else {
    lastMessage_mS = 0;  // reset this so message triggers instantly on next time
    print_info = false;
    print_warning = false;
    return;
  }
  if (print_warning) {
    if (millis() - lastMessage_mS >= MESSAGE_DELAY_mS) {
      json_error_two_data("WARNING", "Generator Overvoltage! Fan Stopping", "limit", GENERATOR_V_MAX, "actual", gen_voltage);
      lastMessage_mS = millis();
    }
  } else if (print_info) {
    if (millis() - lastMessage_mS >= MESSAGE_DELAY_mS) {
      json_error_two_data("INFO", "Generator Voltage Approaching Cutoff Limit", "limit", GENERATOR_V_MAX, "actual", gen_voltage);
      lastMessage_mS = millis();
    }
  }
}



void accelleration_limiter(float turbine_accelleration) {
  bool print_info = false;
  bool print_warning = false;
  if (turbine_accelleration > TURBINE_ACC_MAX_dHZ_S) {
    stop_ESC();
    print_warning = true;
  } else if (turbine_accelleration > TURBINE_ACC_WARNING_dHZ_S) {
    print_info = true;
  } else {
    lastMessage_mS = 0;  // reset this so message triggers instantly on next time
    print_info = false;
    print_warning = false;
    return;
  }
  if (print_warning) {
    if (millis() - lastMessage_mS >= MESSAGE_DELAY_mS) {
      json_error_two_data("WARNING", "Turbine Accelleration Limit Surpassed! Fan Stopping", "limit", TURBINE_ACC_MAX_dHZ_S, "actual", turbine_accelleration);
      lastMessage_mS = millis();
    }
  } else if (print_info) {
    if (millis() - lastMessage_mS >= MESSAGE_DELAY_mS) {
      json_error_two_data("INFO", "Turbine Accelleration Approaching Cutoff Limit", "limit", TURBINE_ACC_MAX_dHZ_S, "actual", turbine_accelleration);
      lastMessage_mS = millis();
    }
  }
}


// oversamples selected analog input averages and decimates, returns structure with ADC value and voltage. (adc_pin, Vref, additional_bits)
analogData_t oversample_AI(const int adc_pin, const float Vref = 5.0, const int n = 4, const int averaging_samples = 5) {
  float samples_f = pow(4, static_cast<float>(n));
  int samples = static_cast<int>(samples_f + 0.5);

  adc_max = pow(2, n + 10);
  long dv = 0;
  for (byte avg = 0; avg < averaging_samples; avg++) {  // averaging loop
    for (int i = 0; i < samples; i++) {                 // oversampling loop
      int newVal = analogRead(adc_pin);
      dv += newVal;
    }
  }

  dv = (dv / averaging_samples);
  dv = dv >> n;
  analogData_t returnVals = { dv, ((Vref / adc_max) * dv) + voltage_correction };
  return returnVals;
}


void isr() {
  uint32_t currentMicros = micros();
  if (currentMicros - previous_rising_edge_us <= 250) {  // debouncing, if ISR is triggered within 250uS of the last, return (equates to 4000 Hz)
    return;
  }
  noInterrupts();
  duration += currentMicros - previous_rising_edge_us;
  previous_rising_edge_us = currentMicros;
  pulsecount++;  // for rotation speed
  pulse_for_rot_count++;
  if (pulse_for_rot_count >= GEN_PULSES_PER_REVOLUTION) {
    gen_rotations++;
    pulse_for_rot_count = 0;
  }
  interrupts();
  // have_detected = true;
}