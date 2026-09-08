


#include "globals.h"

#pragma once


const int JSON_REPORT_SIZE = 150;

void print_data() {
  StaticJsonDocument<JSON_REPORT_SIZE> jsonReport;
  jsonReport[F("timestamp")].set(millis());
  jsonReport[F("data")][F("temp")].set(ambient_temp);
  jsonReport[F("data")][F("press")].set(ambient_press);
  jsonReport[F("data")][F("humid")].set(ambient_humid);
  jsonReport[F("data")][F("airspeed_one")].set(avg_air_speed_one);
  //`jsonReport[F("data")][F("airspeed_two")].set(avg_air_speed_two);
  jsonReport[F("data")][F("generator")][F("adc")].set(busA_data.adcVal);
  jsonReport[F("data")][F("generator")][F("volts")].set(busA_data.voltage);
  jsonReport[F("data")][F("generator")][F("hz")].set(generator_frequency);
  //serializeJson(jsonReport, Serial);
  //Serial.println("");
}