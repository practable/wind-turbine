#include "globals.h"







void setup_pins() {
  // set up LED pins
  for (int i = 0; i < 4; i++) {
    LEDS[i].begin(true);
    delay(300);
  }
  // set up interrupt for frequency measurement
  pinMode(COMPARATOR_INTERRUPT_PIN, INPUT);  // should attach interrupt later
  // set up all other output pins
  for (uint16_t i = 0; i < sizeof(OUTPUT_PINS) / sizeof(OUTPUT_PINS[0]); i++) {
    pinMode(OUTPUT_PINS[i], OUTPUT);
  }
  digitalWrite(I2C_RESET_PIN, HIGH);
}


void sample_data() {
  i2cMux.setPort(0);
  sensors_event_t temp_event, pressure_event, humidity_event;
  bme_temp->getEvent(&temp_event);
  bme_pressure->getEvent(&pressure_event);
  bme_humidity->getEvent(&humidity_event);
  ambient_temp = temp_event.temperature;
  ambient_press = pressure_event.pressure;
  ambient_humid = humidity_event.relative_humidity;
  i2cMux.setPort(1);
  delay(400);
  sample_airspeed_one();
  // i2cMux.setPort(2);
  // sample_airspeed_two();
}

const int JSON_REPORT_SIZE = 300;

void print_data() {
  StaticJsonDocument<JSON_REPORT_SIZE> jsonReport;
  jsonReport[F("timestamp")].set(millis());
  jsonReport[F("data")][F("temp")].set(ambient_temp);
  jsonReport[F("data")][F("press")].set(ambient_press);
  jsonReport[F("data")][F("humid")].set(ambient_humid);
  jsonReport[F("data")][F("airspeed_one")].set(avg_air_speed_one);
  jsonReport[F("data")][F("airspeed_two")].set(avg_air_speed_two);
  serializeJson(jsonReport, Serial);
  Serial.println("");
}


void setup() {
  Serial.begin(115200);
  Serial.println("Wind Turbine PCB -> TEST FW");
  delay(500);
  setup_pins();
  disable_fan();
  enable_smoothing();
  enable_load();
  //i2c_scanner();

  setupMux();
  i2cMux.setPort(0);
  if (bme.begin()) {
    Serial.println("{\"info\":\"Environment sensor found\"}");
  }
  i2cMux.setPort(1);
  Serial.println("Looking for Pitots");
  delay(400);
  /* 
  * I2C address of 0x28, on bus 1, with a -1 to +1 PSI range
  */
  pitotOne.Config(&Wire, 0x28, 1.0f, -1.0f);
  delay(400);
  Serial.println("Config pitot One");
  /* Starting communication with the pressure transducer */
  if (!pitotOne.Begin()) {
    Serial.println("{\"error\":\"cannot read from pitot tube One\"}");
  } else {
    Serial.println("Found Pitot One");
  }
  // i2cMux.setPort(2);
  //  pitotTwo.Config(&Wire, 0x28, 1.0f, -1.0f);
  /* Starting communication with the pressure transducer */
  // if (!pitotTwo.Begin()) {
  //   Serial.println("{\"error\":\"cannot read from pitot tube Two\"}");
  // } else {
  //   Serial.println("Found Pitot two");
  // }
  Serial.println("end of setup");
}

void loop() {
  if (sampleDelay.millisDelay(2000)) {
    sample_data();
    print_data();
  }
}
