/* Testing a load balanced logging method for Flash Memory on SAMD21

Imogen Wren 18/03/26


*/



//#include <FlashStorage.h>  // for SAMD21
//#include <FlashAsEEPROM.h>  // alternative method for SAMD21 with EEPROM like API (but erases entire block in one action, lowering lifetime?)


#define DATA_LOG_SIGNATURE 0x9781




// First create the structure for the data we need to save, include an ID, as this will be incremented for each data store so we know which one was written last
// Also include a signature that will help validate the saved data
// Total structure should not exceed 256 Bytes

struct logData_t {
  uint32_t recordID;
  uint32_t motorSeconds;
  uint32_t generatorRotations;
  uint16_t yawsCommanded;
  uint16_t pitchCommanded;
  uint32_t signature;
  // Overloaded operators to allow quick comparasons using boolean operators
  // This also allows us to only compare the data we actually care about
  bool operator==(const logData_t &other) const {
    return motorSeconds == other.motorSeconds && generatorRotations == other.generatorRotations && yawsCommanded == other.yawsCommanded && pitchCommanded == other.pitchCommanded;
  }

  bool operator!=(const logData_t &other) const {
    return !(*this == other);
  }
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
#define X(name) FlashStorage(name, logData_t);
FLASH_LOG_LIST
#undef X

// Build pointer array to allow enumeration through storage objects
#define X(name) &name,
FlashStorageClass<logData_t> *logs[] = {
  FLASH_LOG_LIST
};
#undef X

// Add enum for clarity, this will mean each log can be accessed using logs[log_0_IDX]->write(...); and logs[log_1_IDX]->read(...);
enum LogIndex {
#define X(name) name##_IDX,
  FLASH_LOG_LIST
#undef X
    NUM_LOGS
};

#define LOGGING_PERIOD_MIN 30
#define LOGGING_PERIOD_S LOGGING_PERIOD_MIN * 60
#define LOGGING_PERIOD_mS LOGGING_PERIOD_S * 1000

// And can be enumerated through with patterns like
/*
for (int i = 0; i < NUM_LOGS; i++){
  logs[i]->read(...);
}
*/

logData_t g_recalled_log = {};  // global recalled log updated from memory and then remains constant to act as a comparason untill new data is written to memory
logData_t current_log = {};     // global current_log should be updated on startup from memory, then kept updated locally untill any changes are written to memory once every logging period
bool updatePersistant = false;
//uint32_t log_ID = 0;  // Stores the ID of the last log written (do we actually need this? we can just use the recalled_log.recordID
uint8_t log_IDX = 0;  // stores the INDEX of the last log written



void print_stats(const logData_t &new_data) {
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
  Serial.print(",\"sig\":0x");
  Serial.print(new_data.signature, HEX);
  Serial.println("}");
}




logData_t get_log(uint8_t log_number) {
  logData_t recalled_log = logs[log_number]->read();
  return recalled_log;
}



logData_t get_latest_log() {
  bool data_valid = false;
  uint32_t log_ID = 0;
  logData_t recalled_log;
  for (uint8_t i = 0; i < NUM_LOGS; i++) {  // enumerate through all logs looking for highest ID
    recalled_log = get_log(i);
    Serial.print("printing log: ");
    Serial.println(i);
    print_stats(recalled_log);
    Serial.println();
    if (recalled_log.signature == DATA_LOG_SIGNATURE) {  // data has been written
      Serial.print("Valid Data Found Log_IDX: ");
      Serial.println(i);
      if (recalled_log.recordID >= log_ID) {  // the found record is later than the previous on
        Serial.print("Record ID Greater than last found record, New: ");
        Serial.print(recalled_log.recordID);
        Serial.print(", old: ");
        Serial.println(log_ID);
        log_ID = recalled_log.recordID;
        log_IDX = i;
        data_valid = true;
      }
    }
  }
  if (data_valid) {
    g_recalled_log = get_log(log_IDX);
    Serial.println();
    Serial.print("getting gobal recalled log, IDX: ");
    Serial.println(log_IDX);
    print_stats(g_recalled_log);
    Serial.println();
    return g_recalled_log;
  } else {
    return g_recalled_log;
  }
}

// returns 1 on success,
// returns 0 on data not changed,
// returns -1 on error#]// Maybe?
int16_t write_log(logData_t new_data) {
  if (new_data == g_recalled_log) {
    Serial.println("Data has not changed, returning (not for now)");
  //  return 0;
  }

  new_data.recordID = g_recalled_log.recordID + 1;
  new_data.signature = DATA_LOG_SIGNATURE;
  log_IDX++;  // increment the log index
  if (log_IDX > NUM_LOGS) {
    log_IDX = 0;
  }
  Serial.print("Adding New Record in IDX: ");
  Serial.println(log_IDX);
  print_stats(new_data);
  logs[log_IDX]->write(new_data);
  return 1;
}

void struct_size_check() {
  Serial.print("sizeof{struct}: ");
  Serial.println(sizeof(logData_t));
  Serial.println("Must be less than 256, if so good!");
}

