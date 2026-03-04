/*
 Testing Limits of interrupt based frequency measurements

*/

#include <autoDelay.h>

const int COMPARATOR_INTERRUPT_PIN = 2;

// Generator Frequency Detection

volatile bool have_detected = false;
volatile uint32_t rising_edge_us = 0;
volatile uint32_t previous_rising_edge_us = 0;
volatile uint32_t duration = 0;
volatile uint16_t pulsecount = 0;
uint32_t _duration;  // buffered value to avoid mid interrupt calculations
float generator_frequency = 0;

// Object Definitions
autoDelay sampleDelay;
autoDelay printDelay;

void calculate_frequency() {

  noInterrupts();
  uint32_t _duration = duration;  // need to buffer to avoid glitches
  uint16_t _pulsecount = pulsecount;
  duration = 0;
  pulsecount = 0;
  // have_detected = false;
  interrupts();
  float single_duration = float(_duration) / float(_pulsecount);
  generator_frequency = float(1e6) / float(single_duration);  //float(_duration);
                                                              //generator_frequency *= _pulsecount;
  Serial.print("freq: ");
  Serial.print(generator_frequency);
  Serial.print(" duration: ");
  Serial.print(_duration);
  Serial.print(" single duration: ");
  Serial.print(single_duration);
  Serial.print(" pulse: ");
  Serial.println(_pulsecount);
}




void sample_data() {
  calculate_frequency();
}



void setup() {
  Serial.begin(115200);
  Serial.println("Testing Interrupt based sampling");
  pinMode(COMPARATOR_INTERRUPT_PIN, INPUT);  // should attach interrupt later
previous_rising_edge_us = micros();
  attachInterrupt(digitalPinToInterrupt(COMPARATOR_INTERRUPT_PIN), isr, RISING);  // interrupt 0 is pin 2  // falling because waveform is cleaner
  
}

void loop() {
  // put your main code here, to run repeatedly:
  if (sampleDelay.millisDelay(1000)) {
    sample_data();
  }
}
/*
void isr() {
  uint32_t currentMicros = micros();
  duration = previous_rising_edge_us - currentMicros;
   previous_rising_edge_us = currentMicros;
   pulsecount++;
 // have_detected = true;
}
*/

void isr() {
  uint32_t currentMicros = micros();
  duration = duration + (currentMicros - previous_rising_edge_us);
  previous_rising_edge_us = currentMicros;
  pulsecount++;
  // have_detected = true;
}
