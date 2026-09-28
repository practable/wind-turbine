
#include "persistantLog.h"

// ============================================================================
// Platform-specific storage
// ============================================================================

#if defined(__AVR__)

#pragma message "persistantLog compiled for AVR"

#include <EEPROM.h>

#elif defined(ARDUINO_ARCH_SAMD) || defined(ARDUINO_ARCH_SAM)

#pragma message "persistantLog compiled for SAMD/SAM"

#include <FlashStorage.h>

// ------------------------------------------------------------------------
// SAMD/SAM flash storage
//
// Each FlashStorage object occupies its own storage area.
// ------------------------------------------------------------------------

#define FLASH_LOG_LIST                                                                                                                                                                                                                         \
    X(log_0)                                                                                                                                                                                                                                   \
    X(log_1)                                                                                                                                                                                                                                   \
    X(log_2)                                                                                                                                                                                                                                   \
    X(log_3)                                                                                                                                                                                                                                   \
    X(log_4)                                                                                                                                                                                                                                   \
    X(log_5)                                                                                                                                                                                                                                   \
    X(log_6)                                                                                                                                                                                                                                   \
    X(log_7)                                                                                                                                                                                                                                   \
    X(log_8)                                                                                                                                                                                                                                   \
    X(log_9)

#define X(name) FlashStorage(name, logData_t);

FLASH_LOG_LIST

#undef X

// Array allowing enumeration of FlashStorage objects.

#define X(name) &name,

FlashStorageClass<logData_t> *logs[] = {FLASH_LOG_LIST};

#undef X

#elif defined(ESP32)

#pragma message "persistantLog compiled for ESP32"

#include <Preferences.h>

// One NVS namespace contains all persistent log records.
//
// The actual Preferences instance is global to this implementation
// rather than being exposed in the class header.

// extern Preferences persistentLogStorage;

static constexpr const char *PERSISTENT_LOG_NAMESPACE = "persistLog";

#else

#error "persistantLog: unsupported processor/platform"

#endif

// ============================================================================
// Constructor / Destructor
// ============================================================================

persistantLog::persistantLog() {
    // Members are initialised in the header.
}

// ----------------------------------------------------------------------------

persistantLog::~persistantLog() {

#ifdef ESP32

    // Preferences::end() releases the NVS namespace handle.

    persistentLogStorage.end();

#endif
}

// ============================================================================
// Initialisation
// ============================================================================

void persistantLog::init_log() {

#ifdef ESP32

    // Open the NVS namespace in read/write mode.

    persistentLogStorage.begin(PERSISTENT_LOG_NAMESPACE, false);

#endif

    // Recover the most recent valid record.

    current_log = recall_log_from_mem();

    persistantLog::print_log(current_log); // prints the log data to Serial in JSON format

    g_recalled_log = current_log;
}

// ============================================================================
// Storage information
// ============================================================================

void persistantLog::check_eeprom_length() {

#ifdef __AVR__

    Serial.print("EEPROM Size: ");
    Serial.println(EEPROM.length());

#elif defined(ARDUINO_ARCH_SAMD) || defined(ARDUINO_ARCH_SAM)

    Serial.println("Flash Size: 256 kB - flashUsed");

#elif defined(ESP32)

    Serial.println("Storage: ESP32 NVS");
    Serial.println("Namespace: persistLog");
    Serial.print("Log slots: ");
    Serial.println(NUM_LOGS);
    Serial.print("Bytes per record: ");
    Serial.println(sizeof(logData_t));
    Serial.print("Total logical storage: ");
    Serial.println(NUM_LOGS * sizeof(logData_t));

#endif
}

// ============================================================================
// Print statistics
// ============================================================================

void persistantLog::print_log(const logData_t &new_data) {

    Serial.print("{\"recordID\":");
    Serial.print(new_data.recordID);

    Serial.print(",\"motorSeconds\":");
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

// ============================================================================
// Get one specific record from storage
// ============================================================================

logData_t persistantLog::get_log(uint8_t _log_IDX) {

    logData_t recalled_log{};

    // ------------------------------------------------------------------------
    // Validate index
    // ------------------------------------------------------------------------

    if (_log_IDX >= NUM_LOGS) {
        return recalled_log;
    }

    // ------------------------------------------------------------------------
    // AVR EEPROM
    // ------------------------------------------------------------------------

#ifdef __AVR__

    uint32_t addr = EEPROM.length() - ((NUM_LOGS + 1 - _log_IDX) * sizeof(logData_t));

    // Protect against an invalid address.

    if ((addr + sizeof(logData_t)) <= EEPROM.length()) {
        EEPROM.get(addr, recalled_log);
    }

    // ------------------------------------------------------------------------
    // SAMD / SAM FlashStorage
    // ------------------------------------------------------------------------

#elif defined(ARDUINO_ARCH_SAMD) || defined(ARDUINO_ARCH_SAM)

    recalled_log = logs[_log_IDX]->read();

    // ------------------------------------------------------------------------
    // ESP32 NVS
    // ------------------------------------------------------------------------

#elif defined(ESP32)

    char key[8];

    snprintf(key, sizeof(key), "log%u", _log_IDX);

    // getBytes() returns zero if the key does not exist.

    size_t bytesRead = persistentLogStorage.getBytes(key, &recalled_log, sizeof(logData_t));

    // If the key does not exist or has the wrong size,
    // treat it as an empty record.

    if (bytesRead != sizeof(logData_t)) {

        memset(&recalled_log, 0, sizeof(logData_t));
    }

#endif

    return recalled_log;
}

// ============================================================================
// Find latest record in persistant memory
// ============================================================================

logData_t persistantLog::recall_log_from_mem() {

    bool data_valid = false;

    uint32_t latest_record_ID = 0;

    logData_t recalled_log{};

    log_IDX = 0;

    // ------------------------------------------------------------------------
    // Search all storage slots
    // ------------------------------------------------------------------------

    for (uint8_t i = 0; i < NUM_LOGS; i++) {

        recalled_log = get_log(i);

        // Only records containing the expected signature are valid.

        if (recalled_log.signature != DATA_LOG_SIGNATURE) {
            continue;
        }

        // Find the record with the highest ID.

        if (!data_valid || recalled_log.recordID >= latest_record_ID) {

            latest_record_ID = recalled_log.recordID;

            log_IDX = i;

            data_valid = true;
        }
    }

    // ------------------------------------------------------------------------
    // Valid record found
    // ------------------------------------------------------------------------

    if (data_valid) {

        g_recalled_log = get_log(log_IDX);

        return g_recalled_log;
    }

    // ------------------------------------------------------------------------
    // No valid records
    //
    // Start from a clean zeroed structure.
    // ------------------------------------------------------------------------

    memset(&g_recalled_log, 0, sizeof(g_recalled_log));

    log_IDX = 0;

    return g_recalled_log;
}

// ============================================================================
// Write new log to persistant memory
// ============================================================================

int16_t persistantLog::write_persistant_log(logData_t *new_data) {

    if (new_data == nullptr) { // not a pointer any longer, why did we want to check for nullptr?
        return -1;
    }

    // ------------------------------------------------------------------------
    // Don't write identical data.
    //
    // Compare before modifying recordID/signature.
    // ------------------------------------------------------------------------

    if (*new_data == g_recalled_log) {

        Serial.println(F("{\"info\":\"Data has not changed, returning\"}"));

        return 0;
    }

    // ------------------------------------------------------------------------
    // Create new record ID
    // ------------------------------------------------------------------------

    new_data->recordID = g_recalled_log.recordID + 1;

    // Mark record as valid.

    new_data->signature = DATA_LOG_SIGNATURE;

    // ------------------------------------------------------------------------
    // Advance circular buffer index
    // ------------------------------------------------------------------------

    log_IDX++;

    if (log_IDX >= NUM_LOGS) {
        log_IDX = 0;
    }

    Serial.print(F("{\"info\":\"Adding New Record\",\"IDX\":"));

    Serial.print(log_IDX);

    Serial.println(F("}"));

    print_log(*new_data);

    // ========================================================================
    // AVR
    // ========================================================================

#ifdef __AVR__

    uint32_t addr = EEPROM.length() - ((NUM_LOGS + 1 - log_IDX) * sizeof(logData_t));

    if ((addr + sizeof(logData_t)) > EEPROM.length()) {
        return -1;
    }

    // EEPROM.put() only writes bytes that actually changed on AVR.

    EEPROM.put(addr, *new_data);

    // ========================================================================
    // SAMD / SAM
    // ========================================================================

#elif defined(ARDUINO_ARCH_SAMD) || defined(ARDUINO_ARCH_SAM)

    logs[log_IDX]->write(*new_data);

    // ========================================================================
    // ESP32
    // ========================================================================

#elif defined(ESP32)

    char key[8];

    snprintf(key, sizeof(key), "log%u", log_IDX);

    size_t bytesWritten = persistentLogStorage.putBytes(key, new_data, sizeof(logData_t));

    Serial.print("Bytes Written: ");
    Serial.println(bytesWritten);

    // Check that the complete structure was stored.

    if (bytesWritten != sizeof(logData_t)) {

        Serial.println(F("{\"error\":\"Failed to write persistent log\"}"));

        return -1;
    } else {
    }

#else

    return -1;

#endif

    // ------------------------------------------------------------------------
    // Update RAM copies only after successful storage.
    // ------------------------------------------------------------------------

    g_recalled_log = *new_data;

    current_log = *new_data;

    return 1;
}

// ============================================================================
// Update persistant log using current_log as the source
// ============================================================================

int16_t persistantLog::update_persistant_log() { return write_persistant_log(&current_log); }

// ============================================================================
// Get current log
// ============================================================================

logData_t persistantLog::return_current_log() { return current_log; }

// ============================================================================
// Update current log without writing to persistent storage
// ============================================================================

void persistantLog::update_current_log(logData_t *new_data) {

    if (new_data == nullptr) {
        return;
    }

    current_log = *new_data;
}

// ============================================================================
// Structure/storage size check
// ============================================================================

void persistantLog::struct_size_check() {

    Serial.print("sizeof(logData_t): ");
    Serial.println(sizeof(logData_t));

#ifdef __AVR__

    Serial.print("EEPROM size: ");
    Serial.println(EEPROM.length());

    Serial.print("EEPROM records possible: ");
    Serial.println(EEPROM.length() / sizeof(logData_t));

#elif defined(ARDUINO_ARCH_SAMD) || defined(ARDUINO_ARCH_SAM)

    Serial.println("FlashStorage record must fit within available FlashStorage area.");

#elif defined(ESP32)

    Serial.print("ESP32 NVS record size: ");
    Serial.println(sizeof(logData_t));

    Serial.print("ESP32 logical storage for ");
    Serial.print(NUM_LOGS);
    Serial.print(" records: ");
    Serial.println(NUM_LOGS * sizeof(logData_t));

#endif
}