
#include "stateMachine.h"
#include "stateConfig.h"
//#include "states.h"
#include "globals.h"


void sm_Run(jsonStateData_t &stateData) {
  if (smState < NUM_STATES) {
#if DEBUG_STATE_MACHINE == true
    if (lastState != smState) {
      char buffer[14];
      Serial.print("{\"sm\":\"");
      strcpy_P(buffer, (char *)pgm_read_ptr(&(stateNames[smState])));  // Necessary casts and dereferencing, just copy.
      Serial.print(buffer);
      //  Serial.print(stateNames[smState]);   // old RAM heavy version
      Serial.println(F("\"}"));
    }
#endif
    (*StateMachine[smState].func)(stateData);

  } else {
    sm_state_wait(stateData);
    Serial.println("sm: Exception -> NUM_STATES exceeded");
  }
}