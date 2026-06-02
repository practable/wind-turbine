#include "HardwareSerial.h"
#pragma once

#include "globals.h"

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



#ifdef __AVR__ || defined(ARDUINO_ARCH_SAMD) || defined(ARDUINO_ARCH_SAM)
void isr() {  
  uint32_t currentMicros = micros();
  noInterrupts();
#elif defined(ESP32)
void IRAM_ATTR isr() {
  uint32_t currentMicros = (uint32_t)esp_timer_get_time();
#endif


  if (currentMicros - previous_rising_edge_us <= 250) {  // debouncing, if ISR is triggered within 250uS of the last, return (equates to 4000 Hz)
    return;
  }

  duration += currentMicros - previous_rising_edge_us;
  previous_rising_edge_us = currentMicros;
  pulsecount = +1;  // for rotation speed
  pulse_for_rot_count++;
  if (pulse_for_rot_count >= GEN_PULSES_PER_REVOLUTION) {
    gen_rotations++;
    pulse_for_rot_count = 0;
  }
#ifdef __AVR__ || defined(ARDUINO_ARCH_SAMD) || defined(ARDUINO_ARCH_SAM)
  interrupts();
#endif
}


/*  NOTE: Better way to count pulses in ESP32, dont have time to implement right now but hope to later!

ESP32 PCNT-based pulse counter (Arduino)
1. Setup PCNT unit
#include "driver/pcnt.h"

#define PCNT_UNIT      PCNT_UNIT_0
#define PCNT_CHANNEL   PCNT_CHANNEL_0
#define PULSE_INPUT_PIN  4   // change to your sensor pin

volatile int32_t pulsecount = 0;
2. Configure PCNT
void setupPCNT() {
  pcnt_config_t pcnt_config = {
    .pulse_gpio_num = PULSE_INPUT_PIN,
    .ctrl_gpio_num = PCNT_PIN_NOT_USED,
    .channel = PCNT_CHANNEL,
    .unit = PCNT_UNIT,

    // Count on rising edge
    .pos_mode = PCNT_COUNT_INC,
    .neg_mode = PCNT_COUNT_DIS,

    .lctrl_mode = PCNT_MODE_KEEP,
    .hctrl_mode = PCNT_MODE_KEEP,

    .counter_h_lim = 32767,
    .counter_l_lim = -32768
  };

  pcnt_unit_config(&pcnt_config);

  // Filter (debounce noise like your 250 µs ISR filter)
  pcnt_set_filter_value(PCNT_UNIT, 1000);  // adjust ~noise level
  pcnt_filter_enable(PCNT_UNIT);

  pcnt_counter_pause(PCNT_UNIT);
  pcnt_counter_clear(PCNT_UNIT);
  pcnt_counter_resume(PCNT_UNIT);
}
3. Read pulse count (safe + clean)
void updatePulseCount() {
  int16_t count = 0;
  pcnt_get_counter_value(PCNT_UNIT, &count);
  pulsecount = count;
}
4. Reset for RPM calculation

Instead of manually tracking pulses in ISR:

void resetPulseCount() {
  pcnt_counter_clear(PCNT_UNIT);
}
5. Example RPM calculation

Assume:

GEN_PULSES_PER_REVOLUTION pulses per revolution
sample every 1 second
unsigned long lastTime = 0;

void loop() {
  if (millis() - lastTime >= 1000) {

    updatePulseCount();

    float rpm = (pulsecount * 60.0) / GEN_PULSES_PER_REVOLUTION;

    Serial.println(rpm);

    resetPulseCount();
    lastTime = millis();
  }
}
6. Debounce replacement (important)

Instead of your:

if (currentMicros - previous <= 250) return;

Use PCNT filter:

pcnt_set_filter_value(PCNT_UNIT, 1000);

Filter value is in APB clock cycles (~80 MHz), so:

1000 ≈ ~12.5 µs filtering
increase if you have noisy turbine signals
7. Optional: interrupt only on overflow (not every pulse)

You can also attach an interrupt only for overflow:

pcnt_event_enable(PCNT_UNIT, PCNT_EVT_H_LIM);
pcnt_isr_register(...);



*/