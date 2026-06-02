



void task_readSerial(void *pvParameters){
  // Json Messenger & State Machine

 
  for (;;) {
      jsonStateData_t nextState_data = jsonRX.jsonReadSerialLoop();
    
    if (nextState_data.cmd_received) {
      // Check if the queue exists AND if there is any free space in the queue
      if (QueueHandle != NULL && uxQueueSpacesAvailable(QueueHandle) > 0) {
        int max_length = message.line_length < MAX_LINE_LENGTH ? message.line_length : MAX_LINE_LENGTH - 1;
        for (int i = 0; i < max_length; ++i) {
          message.line[i] = Serial.read();
        }
        message.line_length = max_length;
        message.line[message.line_length] = 0;  // Add the terminating nul char

        // The line needs to be passed as pointer to void.
        // The last parameter states how many milliseconds should wait (keep trying to send) if is not possible to send right away.
        // When the wait parameter is 0 it will not wait and if the send is not possible the function will return errQUEUE_FULL
        int ret = xQueueSend(QueueHandle, (void *)&message, 0);
        if (ret == pdTRUE) {
          // The message was successfully sent.
        } else if (ret == errQUEUE_FULL) {
          // Since we are checking uxQueueSpacesAvailable this should not occur, however if more than one task should
          //   write into the same queue it can fill-up between the test and actual send attempt
          Serial.println("The `TaskReadFromSerial` was unable to send data into the Queue");
        }  // Queue send check
      }    // Queue sanity check
    } else {
      delay(100);  // Allow other tasks to run when there is nothing to read
    }              // Serial buffer check
  }                // Infinite loop
}