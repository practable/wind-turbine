/* Testing a load balanced logging method for Flash Memory on SAMD21

Imogen Wren 18/03/26


*/



#include <FlashStorage.h>  // for SAMD21
//#include <FlashAsEEPROM.h>  // alternative method for SAMD21 with EEPROM like API (but erases entire block in one action, lowering lifetime?)


#define DATA_LOG_SIGNATURE 0x9781




// First create the structure for the data we need to save, include an ID, as this will be incremented for each data store so we know which one was written last
// Also include a signature that will help validate the saved data
// Total structure should not exceed 256 Bytes

struct lifetimeStruct_t {
  uint32_t recordID;
  uint32_t motorSeconds;
  uint32_t generatorRotations;
  uint16_t yawsCommanded;
  uint16_t pitchCommanded;
  uint32_t signature;
};


// create a number of flash storage objects
// FlashStorage(log_0, secretObject::lifetimeStruct_t); // this creates a single log, we want an enumerated list of logs, each 256 Bytes big as they will each occupy one eraseable block
// then we can do load balancing across multiple areas of memory and avoid stressing one.
// SAMD21 has 1024 contiguous memory zones for flash, however, it shares this space with program code, constants etc. so useable slots is:
// useable flash - 256 kB
// Used Flash ~ U
// MaxBlocks = (256 kB - U) / 256 B 

// 10 blocks is probably fine, plus at least 1 or 2 blocks for secretObject, and 1 additional block for preindexing information to speed up searches.

// Macros defined by chatGPT so use with pinch of salt
// define the list
#define FLASH_LOG_LIST \
  X(log_0) \
  X(log_1) \
  X(log_2) \
  X(log_3) \
  X(log_4) \
  X(log_5) \
  X(log_6) \
  X(log_7) \
  X(log_8) \
  X(log_9) 

// Expand into objects
#define X(name) FlashStorage(name, secretObject::lifetimeStruct_t);
FLASH_LOG_LIST
#undef X

// Build pointer array to allow enumeration through storage objects
#define X(name) &name,
FlashStorageClass<secretObject::lifetimeStruct_t>* logs[] = {
  FLASH_LOG_LIST
};
#undef X

// Add enum for clarity, this will mean each log can be accessed using logs[log_0_ID]->write(...); and logs[log_1_ID]->read(...);
enum LogIndex {
#define X(name) name##_ID,
  FLASH_LOG_LIST
#undef X
  NUM_LOGS
};

// And can be enumerated through with patterns

/*
for (int i = 0; i < NUM_LOGS; i++){
  logs[i]->read(...);
}


*/


void struct_size_check() {
  Serial.print("sizeof{struct}: ");
  Serial.println(sizeof(lifetimeStruct_t));
  Serial.println("Must be less than 64, if so good!");
}

void print_stats(const lifetimeStruct_t &new_data) {
  Serial.print("{\"recordID\":");
  Serial.print(new_data.recordID);
  Serial.print(",\"motorHours\":");
  Serial.print(new_data.motorSeconds);
  Serial.print(",\"genRotations\":");
  Serial.print(new_data.generatorRotations);
  Serial.print(",\"yaw\":");
  Serial.print(new_data.yawsCommanded);
  Serial.print(",\"pitch\":");
  Serial.print(new_data.pitchCommanded);
  Serial.print(",\"sig\":");
  Serial.print(new_data.signature, HEX);
  Serial.println("}");
}
