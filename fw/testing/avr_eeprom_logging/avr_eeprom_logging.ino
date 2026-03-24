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
  Serial.println("\n\nTesting Basic EEPROM Like Wear Testing Test\n");
  check_eeprom_length();
  struct_size_check();
  delay(2000);
  logData_t recalled_data = get_latest_log();
  Serial.println("Printing Recalled Stats: ");
  print_stats(recalled_data);
  delay(2000);
  recalled_data.generatorRotations++;
  delay(2000);
  Serial.println("Printing new stats (to be saved)");
  print_stats(recalled_data);
  delay(2000);
  Serial.println("writing Log");
  write_log(recalled_data);
  delay(2000);
  Serial.println("Program Finished Writing Changes");
  recalled_data = get_latest_log();
  Serial.println("Printing recalled log");
  print_stats(recalled_data);
}



void loop() {
}
