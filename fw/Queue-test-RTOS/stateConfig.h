/*  stateConfig.h

STEP 1:

- This header defines ALL active states for the state machine, via ENUM and Short text description saved on PROGMEM
 Imogen Heard 08/01/2026


*/

#include <Arduino.h>

#pragma once



// 1. Define all the valid states for the state machine with an enum.
//    - This should include states triggered by user input, but may also contain states that are only accessable programatically
// - Must start with "NULL_STATE"
// - Must end with "NUM_STATES"
typedef enum {
  STATE_NULL,
  STATE_INIT,
  STATE_WAIT,
  STATE_SET_FAN,
  STATE_SET_YAW,
  STATE_SET_PITCH,
  STATE_STOP,
  STATE_BUMP,
  STATE_SET_LOAD,
  STATE_SET_SMOOTHING,
  STATE_MOTOR_RUNTIME,
  STATE_GEN_ROTATIONS,
  STATE_YAW_CMNDED,
  STATE_PITCH_CMNDED,
  STATE_SAMPLERATE,
  STATE_PRINTRATE,
  STATE_STARTSTREAM,
  STATE_STOPSTREAM,
  STATE_SETSECRET,
  STATE_RESET,
  STATE_INFO,  // report settings, cal data and validity to user
  STATE_HELP,
  NUM_STATES  // Sentinal value lets us get the total number of states without manually counting. Do not forget this value, it is important for correct function
} stateDef_t;

//stateDef_t smState = STATE_INIT;
//stateDef_t lastState;


// 2. Then we define two variables to hold the current state enum, and the previous state enum. Holding both these values allows us to compare them as we enter a state,
//    to see if it is the first time we have entered the state.



// new way of defining these text strings to save precious RAM
// User defined states get numbers
// Generic states get letter
// Makes adding and removing states much easier!
// shortened strings to save memory
// longest string 12 chars
const char state_null[] PROGMEM = "NULL";
const char state_0[] PROGMEM = "INIT";
const char state_1[] PROGMEM = "WAIT";
const char state_2[] PROGMEM = "FAN";
const char state_3[] PROGMEM = "YAW";
const char state_4[] PROGMEM = "PITCH";
const char state_5[] PROGMEM = "STOP";
const char state_6[] PROGMEM = "BUMP";
const char state_7[] PROGMEM = "LOAD";
const char state_8[] PROGMEM = "SMOOTH";
const char state_9[] PROGMEM = "MTR_RNTM";
const char state_10[] PROGMEM = "GN_RTS";
const char state_11[] PROGMEM = "YAW_CMDS";
const char state_12[] PROGMEM = "PTCH_CMNDS";
const char state_A[] PROGMEM = "SMPLRT";
const char state_B[] PROGMEM = "PRINTRT";
const char state_C[] PROGMEM = "STREAM";
const char state_D[] PROGMEM = "STPSTREAM";
const char state_E[] PROGMEM = "SETSECRET";
const char state_F[] PROGMEM = "RESET";
const char state_G[] PROGMEM = "INFO";
const char state_H[] PROGMEM = "HELP";


// using generic names means this shouldnt need to change much often

const char *const stateNames[] PROGMEM = {
  state_null,
  state_0, state_1, state_2, state_3, state_4, state_5, state_6, state_7,
  state_8, state_9, state_10, state_11, state_12,
  state_A, state_B, state_C, state_D, state_E,
  state_F, state_G, state_H
};

void get_stateName(stateDef_t state, char *buffer){
     // Serial.print("{\"sm\":\"");
      strcpy_P(buffer, (char *)pgm_read_ptr(&(stateNames[state])));  // Necessary casts and dereferencing, just copy.
     // Serial.print(buffer);
      //  Serial.print(stateNames[smState]);   // old RAM heavy version
     // Serial.println(F("\"}"));
}
// 3. Define a State Names Array, this will allow us to print the enum above in human readable format
// if RAM available and PROGMEM running low use this older method
/*
const char stateNames[][20] PROGMEM = {
  "STATE_INIT",
  "STATE_WAIT",
  "STATE_SERVO",
  "STATE_HOME",
  "STATE_DO_CAL",
  "STATE_SAMPLERATE",
  "STATE_PRINTRATE",
  "STATE_STARTSTREAM",
  "STATE_STOPSTREAM",
  "STATE_PUTSECRET",
  "STATE_GETSECRET",
  "STATE_SAVECAL",
  "STATE_GETCAL",
  "STATE_INFO",
  "STATE_HELP"
};
*/
