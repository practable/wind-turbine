/* Class for managing storing and retreving settings & calibration data from persistant memory


Method developed by: David Reid
Author: Imogen Wren
14/07/2025

Modifications: 25/11/2025
Adding settings structure that allows for different datatypes to be stored
and recalled via an additional structure

Modification: 11/03/2026
  - Change function to allow storing of lifetime data
  - Must be able to be saved and updated by firmware
  - should only be able to be manually adjusted with correct authorisation
  - lifetime data should be stored, even if secret is not yet set
  - developed for SAMD21/IoT33


*/


//#pragma once

#ifndef secretObject_h
#define secretObject_h

#if (ARDUINO >= 100)
#include "Arduino.h"
#else
#include "WProgram.h"
#endif

//#include <FlashStorage_STM32.h>
//#include <EEPROM.h>  -> moved to .cpp file to stop warnings
#include <FlashStorage.h>  // for SAMD21
//#include <FlashAsEEPROM.h>

#define SECRETOBJECT_VERSION "V2.0.0"  // Not guarenteed to be backwards compatable with V1.x.x
#define EEPROM_START_ADDRESS 0xFF      // define start point for any persistant memory use
#define FLASH_WRITES_MAX 25            // define number of writes untill firmware must be re-programmed
#define SECRET_LEN_MAX 9

#define PROGRAM_SIGNATURE 0x7B2  // // change this when re-writing firmware to enable overwrite of calibration data

//#define MEMORY_OBJECT FlashStorage_STM32  // might actually just be EEPROM  // replace with suitable persistant memory object for platform
// Arduino SAMD21: FlashStorage    // untested
// Arduino ARM: EEPROM

// New settings for circular logging
// FLASH info for SAMD21
/*
| property         | size                            |
| ---------------- | ------------------------------- |
| page             | 64 bytes                        |
| row (erase unit) | **256 bytes**                   |
| endurance        | **10,000 erase cycles per row** |
*/

#define ROW_SIZE 256
//#define RECORD_SIZE sizeof(Record)

#define ROWS 8
//#define RECORDS_PER_ROW (ROW_SIZE / RECORD_SIZE)

//#define TOTAL_RECORDS (ROWS * RECORDS_PER_ROW)

#define FLASH_BASE 0x0003E000  // for periodic logging




class secretObject {

public:

  // constructor
  secretObject();

  // Public Lifetime Data Struct -> modify for specific use case
  // this data struct will be read-only by user untill secret is set
  // NOTE, this will require different functions for writing from firmware directly,
  // and writing from user request. These will be labelled safe and unsafe methods. The unsafe method should never be used
  // as part of the user interface!
  // This structure will use circular log structuring to avoid writing one flash entry repeatibly,
  // as this data may be updated frequently
  struct lifetimeStruct_t {
    uint32_t recordID;  // sequential number to ID the newest data
    float motorHours;
    uint32_t generatorRotations;
    uint16_t yawsCommanded;
    uint16_t pitchCommanded;
    uint32_t signature;  // Signature is written last to ID valid data
  };

  // Also keep an indexing structure, this will be used to save the location of the current record to avoid having to search though all records to find highest value
  struct index_t {
    uint32_t writeIndex;
    uint32_t recordID;
    uint32_t signature;
  };


  // Public Calibration struct -> modify for specific use case (needed to pass cal data + flag out of library)
  struct calStruc_t {
    bool calValid;
    float calData;
  };

  // keeping these two structures seperate as changing one does not always neccessitate changing the other

  // Public settings struct -> modify for specific use case (needed to pass settings data + flag out of library)
  struct settingsStruc_t {
    uint8_t settingsValid;  // instead of bool this should be int which sets bits true for each data that is entered
    char material[16];
    char diameter[8];
    int16_t angleMax;
    int16_t loadMax;
  };

  // due to current limitiations in jsonMessenger, each settings value will need its own state and function call
  // jsonMessenger has to change to accomidate materials char string with auth code



  bool cal_is_secure();
  bool cal_is_valid();
  bool settings_valid();
  void get_cal_helper();
  void put_cal_helper();
  secretObject::calStruc_t get_cal();
  secretObject::settingsStruc_t get_settings();
  void init_lifetime_storage();
  secretObject::lifetimeStruct_t read_lifetime();  // helper function
  secretObject::lifetimeStruct_t get_lifetime();   // not sure yet what the difference will be
  void erase_lifetime_row(uint32_t row);
  void set_secret(const char *secret);
  void set_cal_value(float calValue, const char *secret);
  void set_settings_data(const char *material, const char *diameter, int16_t angleMax, int16_t loadMax, const char *secret);  // this would be a fantastic way of building this functionality, however due to limitations in jsonMessenger, its not going to work
  void set_material(const char *material, const char *secret);                                                                // These individal functions are going to be the only way to implement this for now
  void set_diameter(const char *diameter, const char *secret);
  void set_angle_max(int16_t angleMax, const char *secret);
  void set_load_max(int16_t loadMax, const char *secret);
  void set_lifetime_data_unsafe(const lifetimeStruct_t *new_data);                    // use this function for internal FW writes to memory DO NOT EXPOSE TO USERS
  void set_lifetime_data_safe(const lifetimeStruct_t *new_data, const char *secret);  // use this function for external/user commanded writes to lifetime logs
  void report_cal();
  void report_settings();
  void safe_copy_string(char *target, const char *newString, uint8_t targetLength);

// dont like this declared here but broken otherwise?



private:

  const uint16_t record_size = sizeof(lifetimeStruct_t);
  const uint16_t records_per_row = ROW_SIZE / record_size;
  const uint16_t total_records = ROWS * records_per_row;




  //EEprom Variables
  const int WRITTEN_SIGNATURE = PROGRAM_SIGNATURE;  //0x98C7AB1E;  // Arbitary signature to check for existing encoder offset value in persistant memory (practable)


  // Private cal struc -> stores the cal data in persistant memory, keep private to prevent library users accidently passing this structure out of the library and exposing the secret
  struct Calibration {
    int signature;  // hard coded signature to avoid arbitary data being returned as true, written with secret
    bool secure;    // Set this true when secret is first written
    bool calValid;  // Set this true when calibration data is first written -> want to change this to calValid, but preserving backwards compatability
    uint8_t settingsValid;
    char secret[SECRET_LEN_MAX + 1];  // Secret string for authorising calibration updates // now -> 8 char password (too long ->)(typically a uuid of 36 chars in form 8-4-4-4-12)
    int writes;                       // Count number of remaining writes we'll permit
                                      // You can change the values below here to suit your experiment
    char material[16];
    char diameter[8];
    int16_t angleMax;
    int16_t loadMax;
    float calData;  // Scale factors / calibration / offset data
  };

  // Create a global "Calibration" variable and call it cal
  Calibration cal;





  // Reserve a portion of flash memory to store a "Calibration" and
  // call it "cal_store".
  // dont think this works
  //FlashStorage_STM32(cal_store, Calibration);  // SAMD21 method only

  // Private Functions

  bool cal_pre_check(secretObject::Calibration calStruc_t, const char *secret);
  void set_bit(uint8_t *valid, uint8_t bit);         // used for flagging using single bits
  bool is_valid(uint8_t *valid, const uint8_t key);  // compares the flag variable against a key value
  void print_bin(uint8_t binVal);                    // prints a 4 bit int as binary
  void settings_update_msg();                        // updates user that settings have been updated
};



#endif
