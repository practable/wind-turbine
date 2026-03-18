/*

Page size: 64 bytes

Row size: 256 bytes (4 pages)

Erase happens per row

You can only change bits from 1 → 0 without erase


*/

#include "persistant_logging_iot.h"





void setup() {
  Serial.begin(115200);
  delay(2500);
  Serial.println("Testing Basic EEPROM Like Wear Testing Test");
  struct_size_check();
  delay(2000);
  lifetimeStruct_t recalled_data = readLatest();
  print_stats(recalled_data);
  delay(2000);
  recalled_data.generatorRotations += 2;
  delay(2000);
  print_stats(recalled_data);
  delay(2000);
  writeRecord(recalled_data);
  delay(2000);
  Serial.println("Program Finished Writing Changes");
}



void loop() {
}
