/*  globals.h
      Define all user set values, global constants, global vars, included libraries and global objects

      Imogen Heard
      21/03/2025
*/

#pragma once

#ifndef globals_h
#define globals_h

#if (ARDUINO >= 100)
#include <Arduino.h>
#else
#include <wProgram.h>
#endif

// #pragma "Use ESP32 Version 3.x.x"

#include "libs.h" // include all libraries used in project

// Program Attributes
#define PROGRAM_NAME "wind-turbine-freeRTOS"
#define FIRMWARE_VERSION "3.0.0"
#define DEVELOPER "Imogen-Wren"

// Limits & Timeouts
#define LIMITS_ENABLED true

// User Options & Program Config
// JSON Reporting
#define PRINT_JSON true
#define PRETTY_PRINT_JSON false
#define JSON_TX_BUFFER_SIZE 2000

// Sample & Printing Rates
#define INIT_SAMPLE_RATE_Hz 1
#define INIT_PRINT_RATE_Hz 1

// Utility
#define EEPROM_ADDRESS 0xFF // EEPROM location for calibration data if required

// Debugging
#define DEBUG_STATES false
#define DEBUG_STATE_MACHINE true

extern const float adc_Vref;

extern instrumentData_t datastore;

// globals for queue functions
// Define the Queue Handler
extern QueueHandle_t QueueHandle;
extern const int QueueElements; // = 10;
                                // Normally we would define a custom struct here called message_t,
                                // however, we already have a typedef to use jsonStateData_t which is output directly by jsonMessenger,
                                // and accepted by stateMachine, our queue will just bridge the gap between these two
extern jsonStateData_t nextState_data;
extern const jsonStateData_t emptyData;

extern TaskHandle_t servoTaskHandle; // = NULL;

// Object Declaration (+ associated global vars)
// Indicator LEDs
// extern ledObject LEDS[4];

extern ledCtrl leds;

// jsonMessenger Object to handle incoming Serial JSON commands
extern jsonMessenger jsonRX; // create a jsonMessenger object to handle commands received over Serial connection
// stateMachine
extern stateMachine sm;

// JSONerror
extern jsonError error;
// Generator
extern generator gen;
// dP sensor
extern dP_sensor pitot;
// ESC
extern ESC esc;
// Extenal ADC
extern adc ADC;
// BME280 environment Sensor
extern Adafruit_BME280 bme;

extern Adafruit_Sensor *bme_temp;
extern Adafruit_Sensor *bme_pressure;
extern Adafruit_Sensor *bme_humidity;

// Persistant Memory Objects

// SecretObject
extern secretObject memory;

// Lifetime Logging this represents the actual memory object that is written to and read from
extern persistantLog lifeLog;

extern uint32_t lastMotorCountTime_mS; // global to track time since last motor count for lifetime logging

extern logData_t lifeCounters; // global (local, outside library accumilators that are written to memory once every period)

extern logData_t lifeRecall; // recalled data from persistant memory (this already exists local to library, why not just use that?)

// Datastore should be the source of truth, so this will contain the total values. lifeCounters contains the accumilated values since the last write to persistant memory
/*

memory -> persistant data containing calibration & security data.
lifeLog -> persistant data containing lifetime logging data
datastore -> global data "source of truth" for all sensor and state data
lifeCounters -> local accumilated data since last write to persistant memory
lifeRecall -> last recalled persistant data from memory

Lifetime stats displayed to user via jsonReporter -> datastore.lifetime = lifeRecall + lifeCounters


*/

// extern ADS1115_WE adc;
//= ADS1115_WE(I2C_ADDRESS);

// extern const int ESC_MAX_PULSE_WIDTH;
// extern const int ESC_MIN_PULSE_WIDTH;
// extern const int ESC_UPPER_LIMIT;
// extern const int ESC_LOWER_LIMIT;
// extern const uint32_t FAN_TIMEOUT_S;   // 5 mins
// extern const uint32_t ESC_TIMEOUT_S;  //2 hours

extern const float fan_speed_max;
extern const float fan_speed_min;
extern const float fan_speed_bump;
extern const uint32_t bump_time_mS;

// Example of state enum, can be more useful than bools as easily expanded to additional states
/*
typedef enum {
  ESC_INIT,  // Initial State  (not used atm)
  ESC_DISABLED,
  ESC_ENABLED,
  ESC_RUNNING,
  ESC_BUMP,
  ESC_STOPPING,
  ESC_STOPPED
} escStatus_t;

static char esc_stateNames[][12] = {
  "INIT",
  "DISABLED",
  "ENABLED",
  "RUNNING",
  "BUMP",
  "STOPPING",
  "STOPPED"
};
*/

// extern escStatus_t escStatus;

extern float fan_speed_target;
extern float fan_speed_current;
extern uint32_t bump_start_time;
extern uint32_t esc_active_time_mS;

// Servo Stuff
extern servoESP32 yawServo;
extern servoESP32 pitchServo;
extern const int MAX_SERVO_PULSE_WIDTH; //= 2500;  //milliseconds
extern const int MIN_SERVO_PULSE_WIDTH; // = //700;   //milliseconds

extern const float yaw_servo_min;   //= 0;
extern const float yaw_servo_max;   //= 180;
extern const float pitch_servo_min; //= 0;
extern const float pitch_servo_max; // = 180;

extern float yaw_servo_pos;
extern float pitch_servo_pos;

extern float yaw_servo_target;
extern float pitch_servo_target;

extern const float GEN_VOLTAGE_OFFSET;

#endif