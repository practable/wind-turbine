
#include "system.h"
#include <Arduino.h>
//#include <FreeRTOS.h>


/*
void task_readSerial(void *pvParameters) {
  // Json Messenger
  for (;;) {
    jsonStateData_t nextState_data = jsonRX.jsonReadSerialLoop();
    if (nextState_data.cmd_received) {
      LEDS[0].callBlink(4, 20, 60);
      esc_active_time_mS = millis();  // reset watchdog on ESC


      // Check if the queue exists AND if there is any free space in the queue
      if (QueueHandle != NULL && uxQueueSpacesAvailable(QueueHandle) > 0) {
        // The line needs to be passed as pointer to void.
        // The last parameter states how many milliseconds should wait (keep trying to send) if is not possible to send right away.
        // When the wait parameter is 0 it will not wait and if the send is not possible the function will return errQUEUE_FULL
        int ret = xQueueSend(QueueHandle, (void *)&nextState_data, 0);
        if (ret == pdTRUE) {
          // The message was successfully sent.
        } else if (ret == errQUEUE_FULL) {
          // Since we are checking uxQueueSpacesAvailable this should not occur, however if more than one task should
          //   write into the same queue it can fill-up between the test and actual send attempt
          Serial.println("'task_readSerial` wunable to add to Queue");
        }  // Queue send check
      }    // Queue sanity check
    } else {
      delay(100);  // Allow other tasks to run when there is nothing to read
    }              // Serial buffer check
  }                // Infinite loop
}


void task_runStateMachine(void *pvParameters) {
  for (;;) {                         // A Task shall never return or exit.
    jsonStateData_t nextState_data;  // datatype to dequeue
    // One approach would be to poll the function (uxQueueMessagesWaiting(QueueHandle) and call delay if nothing is waiting.
    // The other approach is to use infinite time to wait defined by constant `portMAX_DELAY`:
    if (QueueHandle != NULL) {  // Sanity check just to make sure the queue actually exists
      int ret = xQueueReceive(QueueHandle, &nextState_data, portMAX_DELAY);
      if (ret == pdPASS) {
        char buffer[12];
        get_stateName(nextState_data.stateEnum, buffer);
        // The message was successfully received run the state machine with the new state
        Serial.printf("Dequeued Packet: %s \"%s\"\n", buffer, nextState_data.msg);
        // The item is queued by copy, not by reference, so lets free the buffer after use.
        if (nextState_data.stateEnum != STATE_NULL) {
          smState = nextState_data.stateEnum;
        }
      } else if (ret == pdFALSE) {
        Serial.println("`task_runStateMachine` unable to Dequeue Packet from Queue");
      }
    }  // Sanity check
    //sm_Run(nextState_data);
  }  // Infinite loop
}


*/