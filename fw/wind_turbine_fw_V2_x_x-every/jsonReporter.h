/*  jsonReporter.h

 Functions to load data into a json template and print to Serial Output

*/




#include "globals.h"



void json_error(const char *level, const char *message) {
  StaticJsonDocument<125> jsonError;
  jsonError[level].set(message);
  serializeJson(jsonError, Serial);
  Serial.println();
}

void json_error_data(const char *level, const char *message, const char *label, const float data) {
  StaticJsonDocument<500> jsonError;
  jsonError[level].set(message);
  jsonError[label].set(data);
  serializeJson(jsonError, Serial);
  Serial.println();
}

void json_error_two_data(const char *level, const char *message, const char *label, const float data,const char *label2, const float data2) {
  StaticJsonDocument<500> jsonError;
  jsonError[level].set(message);
  jsonError[label].set(data);
  jsonError[label2].set(data2);
  serializeJson(jsonError, Serial);
  Serial.println();
}


void json_error_type_2_data(const char *level, const char *message,const char *type, const char *label, const float data,const char *label2, const float data2){
  StaticJsonDocument<600> jsonError;
  jsonError[level].set(message);
  jsonError["type"].set(type);
  jsonError[label].set(data);
  jsonError[label2].set(data2);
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

  const char *payload_n = { "payload" };
  const char *servo_n = { "servo" };
  const char *life_n = { "lifetime" };
  const char *sense_n = { "sensors" };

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
  jsonTX[payload_n][F("state")].set(buffer);



  //char buffer[13];
  //const char *ptr = (const char *)pgm_read_word(&stateNames[smState]);
  // strncpy_P(buffer, ptr, sizeof(buffer));
  // buffer[sizeof(buffer) - 1] = "\0";
  // jsonTX[F("payload")][F("state")].set(buffer);

  // jsonTX[F("payload")][F("state")][F("val")].set(smState);  only needed for debugging state machine


  // Output Data
  // jsonTX[F("payload")][F("servo")].set(arbitaryData);
  jsonTX[payload_n]["fan"][F("speed")].set(fan_speed_current);
  jsonTX[payload_n]["fan"][F("target")].set(fan_speed_target);
  jsonTX[payload_n]["fan"][F("state")].set(esc_stateNames[escStatus]);
  jsonTX[payload_n][F("gen")][F("freq")].set(generator_frequency);
  jsonTX[payload_n][F("gen")][F("acc")].set(accelleration_dHz_S);
 // jsonTX[payload_n][F("gen")][F("pulse")].set(pulsecount);
 // jsonTX[payload_n][F("gen")][F("dura")].set(duration/1e6);
  jsonTX[payload_n][F("gen")][F("volts")].set(gen_sense_data.voltage);
  //jsonTX[payload_n][F("wind")][F("speed")].set(current_air_speed_one);
  //jsonTX[payload_n][F("wind")][F("avg")].set(avg_air_speed_one); diff_pressure dP_sense_data
  jsonTX[payload_n]["air"][F("voltage")].set(dP_sense_data.voltage);
  jsonTX[payload_n]["air"][F("dP_Pa")].set(diff_pressure_Pa);
  jsonTX[payload_n]["air"][F("dense")].set(air_density_kg_m3);
  jsonTX[payload_n]["air"][F("speed")].set(airspeed_m_s);



  //jsonTX[payload_n][F("air")][F("speed")].set(current_air_speed_one);


  // For Arrays
  // create all the JSONarrays
  JsonArray jsonArrayOne = jsonTX[payload_n][sense_n].createNestedArray("temp");
  JsonArray jsonArrayTwo = jsonTX[payload_n][sense_n].createNestedArray("press");
  JsonArray jsonArrayThree = jsonTX[payload_n][sense_n].createNestedArray("humid");

  jsonTX[payload_n][servo_n][F("yaw")].set(yaw_servo_pos);
  jsonTX[payload_n][servo_n][F("yaw_trgt")].set(yaw_servo_target);
  jsonTX[payload_n][servo_n][F("pitch")].set(pitch_servo_pos);
  jsonTX[payload_n][servo_n][F("pitch_trgt")].set(pitch_servo_target);

  jsonTX["state"][F("dmmy_ld")].set(load_state);
  jsonTX["state"][F("smooth")].set(smooth_state);

  logData_t current_log = lifeLog.get_current();
  jsonTX[life_n][F("motor_h")].set(float(current_log.motorSeconds + lifeCounters.motorSeconds) / 3600.0);
  jsonTX[life_n][F("gen_rot")].set(current_log.generatorRotations + gen_rotations);
  jsonTX[life_n][F("yaws")].set(current_log.yawsCommanded + lifeCounters.yawsCommanded);
  jsonTX[life_n][F("pitches")].set(current_log.pitchCommanded + lifeCounters.pitchCommanded);

  // jsonTX[F("payload")][("meta")][F("samples")].set(num_samples);
  JsonArray timeArray = jsonTX[payload_n][F("meta")].createNestedArray("time");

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