
#include "secretObject.h"

secretObject storage;

#define SECRET "imogen"

secretObject::lifetimeStruct_t new_life_data;

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("\n\nLifetime Stats Logging Test");
  storage.lifetime_storage_init();
  storage.print_stats(storage.currentStats);

  new_life_data = storage.get_lifetime();
  new_life_data.generatorRotations++;
 // Serial.println(new_life_data.generatorRotations);

 // storage.set_lifetime_data_safe(new_life_data, SECRET);  // use this function for external/user commanded writes to lifetime logs
  delay(4000);
// storage.set_secret(SECRET);
  //delay(4000);
 // storage.set_lifetime_data_safe(new_life_data, SECRET);  // use this function for external/user commanded writes to lifetime logs
 storage.set_lifetime_data_unsafe(new_life_data);
  storage.print_stats(storage.currentStats);
}



void loop() {
}