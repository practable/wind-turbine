/* Testing a load balanced logging method for EEPROM OR Flash Memory on SAMD21

Imogen Wren 18/03/26


*/



//#include <FlashStorage.h>  // for SAMD21
//#include <FlashAsEEPROM.h>  // alternative method for SAMD21 with EEPROM like API (but erases entire block in one action, lowering lifetime?)
#include <EEPROM.h>

#define DATA_LOG_SIGNATURE 0x978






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




logData_t g_recalled_log = {};  // global recalled log updated from memory and then remains constant to act as a comparason untill new data is written to memory
logData_t current_log = {};     // global current_log should be updated on startup from memory, then kept updated locally untill any changes are written to memory once every logging period
bool updatePersistant = false;
//uint32_t log_ID = 0;  // Stores the ID of the last log written (do we actually need this? we can just use the recalled_log.recordID


// Instead of the objects as defined previously, now we are going to start saving data at address, EEPROM.length()-11*sizeof(logData_t), then each subsequent data can be saved at addresses closer to the end of EEPROM
// this should keep it away from any other useage of EEPROM which is at the start.
// We will still use log index, but each index will be saved at address of EEPROM.length()-(11-log_IDX)*sizeof(logData_t)
uint8_t log_IDX = 0;  // stores the INDEX of the last log written
const uint8_t NUM_LOGS = 10;
// In code using NUM_LOGS+1 for address assigning to leave one block free at the end for errors while programming.
// May also use EEPROM.length()-((11*sizeof(logData_t))- sizeof(INDEX_STRUCTURE) as address for saving indexing data, to speed up read & writes


void check_eeprom_length() {
  Serial.print("EEPROM Size: ");
  Serial.println(EEPROM.length());
}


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
  logData_t recalled_log;
  uint32_t addr = EEPROM.length() - ((NUM_LOGS + 1 - log_number) * sizeof(logData_t));
  EEPROM.get(addr, recalled_log);
  return recalled_log;
}



logData_t get_latest_log() {
  bool data_valid = false;
  uint32_t log_ID = 0;
  logData_t recalled_log;
  for (uint8_t i = 0; i < NUM_LOGS; i++) {  // enumerate through all logs looking for highest ID
    recalled_log = get_log(i);
  //  Serial.print("\nprinting log: ");
  //  Serial.println(i);
 //   print_stats(recalled_log);
    if (recalled_log.signature == DATA_LOG_SIGNATURE) {  // data has been written
  //    Serial.print("Valid Data Found Log_IDX: ");
  //    Serial.println(i);
      if (recalled_log.recordID >= log_ID) {  // the found record is later than the previous on
  //      Serial.print("Record ID Greater than last found record, New: ");
  //      Serial.print(recalled_log.recordID);
  //      Serial.print(", old: ");
  //      Serial.println(log_ID);
        log_ID = recalled_log.recordID;
        log_IDX = i;
        data_valid = true;
      }
    }
  }
  if (data_valid) {
    g_recalled_log = get_log(log_IDX);
//    Serial.println();
//    Serial.print("getting gobal recalled log, IDX: ");
 //   Serial.println(log_IDX);
 //   print_stats(g_recalled_log);
//    Serial.println();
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
    return 0;
  }

  new_data.recordID = g_recalled_log.recordID + 1;
  new_data.signature = DATA_LOG_SIGNATURE;
  log_IDX++;  // increment the log index
  if (log_IDX >= NUM_LOGS) {
    log_IDX = 0;
  }
  Serial.print("Adding New Record in IDX: ");
  Serial.println(log_IDX);
  print_stats(new_data);
  uint32_t addr = EEPROM.length() - (((NUM_LOGS + 1) - log_IDX) * sizeof(logData_t));
  EEPROM.put(addr, new_data);
  return 1;
}

void struct_size_check() {
  Serial.print("sizeof{struct}: ");
  Serial.print(sizeof(logData_t));
  Serial.print(", size of EEPROM: ");
  Serial.print(EEPROM.length());
  Serial.print(", Max Records: ");
  Serial.println(EEPROM.length() % sizeof(logData_t));    
  // Serial.println("Must be less than 256, if so good!");
}
