#ifndef PERSISTANTLOG_H
#define PERSISTANTLOG_H

#include <Arduino.h>

#ifndef NUM_LOGS
#define NUM_LOGS 10
#endif

#ifndef DATA_LOG_SIGNATURE
#define DATA_LOG_SIGNATURE 0x504C4F47UL
#endif

#define LOGGING_PERIOD_MIN 30
#define LOGGING_PERIOD_S (LOGGING_PERIOD_MIN * 60UL)
#define LOGGING_PERIOD_mS (LOGGING_PERIOD_S * 1000UL)

// ============================================================================
// Log data
// ============================================================================

struct logData_t {

    uint32_t recordID;
    uint32_t motorSeconds;
    uint32_t generatorRotations;
    uint32_t yawsCommanded;
    uint32_t pitchCommanded;
    uint32_t signature;

    // Compare application data only.
    //
    // recordID and signature are persistence metadata and are deliberately
    // excluded from this comparison.
    bool applicationDataEqual(const logData_t &other) const { return (motorSeconds == other.motorSeconds && generatorRotations == other.generatorRotations && yawsCommanded == other.yawsCommanded && pitchCommanded == other.pitchCommanded); }

    bool operator==(const logData_t &other) const { return applicationDataEqual(other); }

    bool operator!=(const logData_t &other) const { return !applicationDataEqual(other); }
};

// ============================================================================
// Persistent log
// ============================================================================

class persistantLog {

  public:
    persistantLog();
    ~persistantLog();

    void init_log();

    void check_eeprom_length();

    void print_stats(const logData_t &new_data);

    logData_t get_log(uint8_t log_IDX);

    logData_t get_latest_log();

    // Pointer version.
    int16_t write_log(logData_t *new_data);

    int16_t update_log();

    logData_t get_current();

    // Pointer version.
    void write_current(logData_t *new_data);

    void struct_size_check();

  private:
    logData_t current_log{};
    logData_t g_recalled_log{};

    uint8_t log_IDX = 0;
};

// ============================================================================
// Log indexes
// ============================================================================

enum LogIndex {

    LOG_0_IDX = 0,
    LOG_1_IDX,
    LOG_2_IDX,
    LOG_3_IDX,
    LOG_4_IDX,
    LOG_5_IDX,
    LOG_6_IDX,
    LOG_7_IDX,
    LOG_8_IDX,
    LOG_9_IDX,

    NUM_LOG_INDEXES
};

static_assert(NUM_LOGS == NUM_LOG_INDEXES, "NUM_LOGS must match LogIndex enumeration");

// Compatibility with existing code.

#define log_0_IDX LOG_0_IDX
#define log_1_IDX LOG_1_IDX
#define log_2_IDX LOG_2_IDX
#define log_3_IDX LOG_3_IDX
#define log_4_IDX LOG_4_IDX
#define log_5_IDX LOG_5_IDX
#define log_6_IDX LOG_6_IDX
#define log_7_IDX LOG_7_IDX
#define log_8_IDX LOG_8_IDX
#define log_9_IDX LOG_9_IDX

#endif