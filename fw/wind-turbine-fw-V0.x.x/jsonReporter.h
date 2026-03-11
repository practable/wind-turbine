/*  jsonReporter.h

 Functions to load data into a json template and print to Serial Output

*/




#include "globals.h"



void json_error(const char *level, const char *message) {
  StaticJsonDocument<100> jsonError;
  jsonError[level].set(message);
  serializeJson(jsonError, Serial);
  Serial.println();
}



// rounds a number to 2 decimal places
// example: round(3.14159) -> 3.14
float round2(double value) {
  return (int)(value * 100 + 0.5) / 100.0;
}


// rounds a number to X decimal places and ensures fixed width of signed and unsigned
void formatFloat(float value, char *buffer, size_t length, int decimalPlaces = 2) {
  if (length < 4) {  // Ensure buffer is large enough
    if (length > 0) buffer[0] = '\0';
    return;
  }

  char temp[10];  // Temporary buffer

#if !defined(ARDUINO_ARCH_SAMD)
  dtostrf(value, length - 1, decimalPlaces, temp);
#else
  decimalPlaces++;                            // just to stop compiler warning
  snprintf(temp, length - 1, "%.2f", value);  //sizeof(temp
                                              // sprintf(temp, "%.3f", value);
#endif


  // Replace '+' with space for positive numbers
  if (temp[0] == '+') temp[0] = ' ';

  // Right-align by shifting if necessary
  size_t tempLen = strlen(temp);
  if (tempLen < length - 1) {
    size_t padding = length - 1 - tempLen;
    memmove(buffer + padding, temp, tempLen + 1);
    memset(buffer, ' ', padding);
  } else {
    strncpy(buffer, temp, length - 1);
    // buffer[length - 1] = '\0';  // Ensure null termination
  }
  buffer[length - 1] = '\0';  // Ensure null termination
}




void update_json(int16_t num_samples, stateDef_t currentState) {

  StaticJsonDocument<JSON_TX_BUFFER_SIZE> jsonTX;



  // char float_buffer[8];  // buffer to hold fixed length floats
  //freeRAM = ram.getPrintStats("update_json");
  // Header
  jsonTX[F("timestamp")].set(millis());  //Message Timestamp set this last before printing
                                         // Payload
                                         // jsonTX[F("payload")][F("state")][F("val")].set(smState);
                                         // jsonTX[F("payload")][F("state")][F("name")].set(stateNames[smState]);
                                         // jsonTX[F("payload")][F("state")].set(stateNames[smState]);

  // new method to get state name text from progmem
  char buffer[14];
  strcpy_P(buffer, (char *)pgm_read_ptr(&(stateNames[currentState])));  // Necessary casts and dereferencing, just copy.
  jsonTX[F("payload")][F("state")].set(buffer);



  //char buffer[13];
  //const char *ptr = (const char *)pgm_read_word(&stateNames[smState]);
  // strncpy_P(buffer, ptr, sizeof(buffer));
  // buffer[sizeof(buffer) - 1] = "\0";
  // jsonTX[F("payload")][F("state")].set(buffer);

  // jsonTX[F("payload")][F("state")][F("val")].set(smState);  only needed for debugging state machine


  // Output Data
  // jsonTX[F("payload")][F("servo")].set(arbitaryData);
  jsonTX[F("payload")][F("fan")][F("speed")].set(fan_speed_current);
  jsonTX[F("payload")][F("fan")][F("target")].set(fan_speed_target);
  jsonTX[F("payload")][F("fan")][F("state")].set(esc_stateNames[escStatus]);
  jsonTX[F("payload")][F("gen")][F("freq")].set(generator_frequency);
  jsonTX[F("payload")][F("gen")][F("volts")].set(gen_sense_data.voltage);
  jsonTX[F("payload")][F("wind")][F("speed")].set(current_air_speed_one);
  jsonTX[F("payload")][F("wind")][F("avg")].set(avg_air_speed_one);



  // For Arrays
  // create all the JSONarrays
  JsonArray jsonArrayOne = jsonTX[F("payload")][F("sensors")].createNestedArray("temp");
  JsonArray jsonArrayTwo = jsonTX[F("payload")][F("sensors")].createNestedArray("press");
  JsonArray jsonArrayThree = jsonTX[F("payload")][F("sensors")].createNestedArray("humid");

  jsonTX[F("payload")][F("servo")][F("yaw")].set(yaw_servo_pos);
  jsonTX[F("payload")][F("servo")][F("yaw_trgt")].set(yaw_servo_target);
  jsonTX[F("payload")][F("servo")][F("pitch")].set(pitch_servo_pos);
  jsonTX[F("payload")][F("servo")][F("pitch_trgt")].set(pitch_servo_target);

  // jsonTX[F("payload")][("meta")][F("samples")].set(num_samples);
  JsonArray timeArray = jsonTX[F("payload")][F("meta")].createNestedArray("time");

  // for loop to place data into arrays (is it possible to just pass whole string without looping up to 200 times!?)
  for (int i = 0; i < num_samples; i++) {

    char float_buffer_one[8];  // issues caused by reusing buffer
    formatFloat(ambient_temp[i], float_buffer_one, sizeof(float_buffer_one), 2);
    jsonArrayOne.add(float_buffer_one);

    char float_buffer_two[8];
    formatFloat(ambient_press[i], float_buffer_two, sizeof(float_buffer_two), 2);
    jsonArrayTwo.add(float_buffer_two);


    char float_buffer_three[8];
    formatFloat(ambient_humid[i], float_buffer_three, sizeof(float_buffer_three), 2);
    jsonArrayThree.add(float_buffer_three);

    timeArray.add(timestamp_array[i]);
  }




  // Meta Data & Debugging
  //jsonTX[F("meta")][F("sizeof")].set(sizeof(jsonTX));


  // int JSON_bytes = sizeof(jsonTX);  // used for debugging
  //Serial.print("Size of JSON: ");
  //Serial.println(JSON_bytes);

  if (PRINT_JSON) {
#if PRETTY_PRINT_JSON == true
    //#pragma JSON set to Pretty Print !-May experience problems with Machine Parsing
    serializeJsonPretty(jsonTX, Serial);
#else
    //#pragma JSON set to standard JSON output - For human readability try enabling Pretty Print !
    serializeJson(jsonTX, Serial);
#endif
    Serial.print(F("\n"));
  }
}