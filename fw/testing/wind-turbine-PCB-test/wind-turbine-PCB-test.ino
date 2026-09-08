#include "globals.h"







void setup_pins() {
  // set up LED pins
  for (int i = 0; i < 4; i++) {
    LEDS[i].begin(true);
    delay(300);
  }
  // set up interrupt for frequency measurement
  pinMode(COMPARATOR_INTERRUPT_PIN, INPUT);  // should attach interrupt later

  attachInterrupt(digitalPinToInterrupt(COMPARATOR_INTERRUPT_PIN), isr, FALLING);  // interrupt 0 is pin 2  // falling because waveform is cleaner
  // set up all other output pins
  for (uint16_t i = 0; i < sizeof(OUTPUT_PINS) / sizeof(OUTPUT_PINS[0]); i++) {
    pinMode(OUTPUT_PINS[i], OUTPUT);
  }
  digitalWrite(I2C_RESET_PIN, HIGH);
}


void sample_data() {
  i2cMux.setPort(0);
  // delay(100);
  sensors_event_t temp_event, pressure_event, humidity_event;
  bme_temp->getEvent(&temp_event);
  bme_pressure->getEvent(&pressure_event);
  bme_humidity->getEvent(&humidity_event);
  ambient_temp = temp_event.temperature;
  ambient_press = pressure_event.pressure;
  ambient_humid = humidity_event.relative_humidity;
  i2cMux.setPort(1);
  sample_airspeed_one();
  busA_data = oversample_AI(GENERATOR_VOLTAGE_SENSE_PIN, 5.0, 4);
  calculate_frequency();
  // i2cMux.setPort(2);
  // sample_airspeed_two();
}





void setup() {
  Serial.begin(115200);
  Serial.println("Wind Turbine PCB -> TEST FW");
  // delay(500);
  setup_pins();
  disable_esc();
  enable_smoothing();
  enable_load();
  setupMux();
  delay(300);
  i2cMux.setPort(0);
  if (bme.begin()) {
    Serial.println("{\"info\":\"Environment sensor found\"}");
  }
  delay(200);
  i2cMux.setPort(1);  // port 1 does not seem to be working
                      //  Serial.println("Looking for Pitots");
  delay(300);
  // Serial.println("Config pitot One");

  while (!pitot_A.Begin()) {
    if (request_bytes()) {
      Serial.println("Found Pitot A");
    } else {
      Serial.println("{\"error\":\"cannot read from pitot tube A\"}");
    }
  }

   yawServo.attach(YAW_PIN, MIN_SERVO_PULSE_WIDTH, MAX_SERVO_PULSE_WIDTH);
  pitchServo.attach(PITCH_PIN, MIN_SERVO_PULSE_WIDTH, MAX_SERVO_PULSE_WIDTH);

  yawServo.write(0);
  pitchServo.write(0);


  //  setup_ESC();
  Serial.println("end of setup");
}

bool test_enable = true;

void loop() {

  if (test_enable) {
    enable_esc();
    delay(2000);
    esc.write(25);
    delay(2000);
    esc.write(0);
    disable_esc();
    test_enable = false;
  }



  if (sampleDelay.millisDelay(1000)) {
    sample_data();
  }
  if (printDelay.millisDelay(1000)) {
    print_data();
  }
  if (testDelay.millisDelay(5000)) {
 //   int16_t randomPos = random(0, 180);
  //  Serial.print("position: ");
 //  Serial.println(randomPos);
 //   yawServo.write(randomPos);
  //  pitchServo.write(randomPos);
  }
}


void isr() {
  uint32_t currentMicros = micros();
  duration += currentMicros - previous_rising_edge_us;
  previous_rising_edge_us = currentMicros;
  pulsecount++;
  // have_detected = true;
}



/*
  if (digitalRead(COMPARATOR_INTERRUPT_PIN)) {
    detected_high = micros();
    detect_high = true;
  } else {
    detected_low = micros();
    detect_high = false;
  }

*/
