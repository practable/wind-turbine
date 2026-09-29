
#include "tasks.h"
// #include "globals.h"

void setup_x_tasks() {}

void task_enqueue_command(void *pvParameters) {
    jsonStateData_t nextState_data;
    for (;;) {
        jsonRX.jsonReadSerialLoop(nextState_data);
        if (nextState_data.cmd_received) {
            // jsonRX.printJSONdata(&nextState_data);
            //  print_json_state_data(nextState_data);
            // Check if the queue exists AND if there is any free space in the queue
            //   Serial.printf("Stack low water: %u bytes\n", uxTaskGetStackHighWaterMark(NULL) * 4);
            if (QueueHandle != NULL && uxQueueSpacesAvailable(QueueHandle) > 0) {
                // The queue element needs to be passed as pointer to void.
                // The last parameter states how many milliseconds should wait (keep trying to send) if is not possible to send right away.
                // When the wait parameter is 0 it will not wait and if the send is not possible the function will return errQUEUE_FULL
                int ret = xQueueSend(QueueHandle, (void *)&nextState_data, 1000);
                if (ret == pdTRUE) {
                    // The message was successfully sent.
                    // Serial.println("message enqueued");
                } else if (ret == errQUEUE_FULL) {
                    // Since we are checking uxQueueSpacesAvailable this should not occur, however if more than one task should
                    //   write into the same queue it can fill-up between the test and actual send attempt
                    Serial.println("The `task_enqueue_command` was unable to send data into the Queue");
                } // Queue send check
            } // Queue sanity check
        } else {        // no command has been recevied;
            delay(100); // allow other tasks to run
        } // new message check
    } // infinite loop
}

void task_dequeue_command(void *pvParameters) {
    for (;;) {
        // jsonStateData_t nextState_data;   going to make this global
        // One approach would be to poll the function (uxQueueMessagesWaiting(QueueHandle) and call delay if nothing is waiting.
        // The other approach is to use infinite time to wait defined by constant `portMAX_DELAY`:
        if (QueueHandle != NULL) {                                                // Sanity check just to make sure the queue actually exists
            int ret = xQueueReceive(QueueHandle, &nextState_data, portMAX_DELAY); // portMAX_DELAY
                                                                                  //   Serial.printf("Stack low water: %u bytes\n", uxTaskGetStackHighWaterMark(NULL) * 4);
            if (ret == pdPASS) {
                // The message was successfully received
                //   Serial.println("message dequeued");
                // jsonRX.printStateData(nextState_data);
                // print_json_state_data(nextState_data);
                leds.flash_led(LED_BLUE);
                sm.change_state(nextState_data.stateEnum);
            } else if (ret == pdFALSE) {
                Serial.println("The `task_dequeue_command` was unable to receive data from the Queue");
            }
        } // Sanity check
    } // Infinite loop
}

void task_run_statemachine(void *pvParameters) {
    for (;;) {
        // Serial.printf("STATE = %d\n", sm.smState);
        sm.sm_Run(nextState_data);
        vTaskDelay(pdMS_TO_TICKS(5));
        //  taskYIELD();  -> started crashing do not use for now
    }
}

void task_run_servos(void *pvParameters) {
    int8_t pitchState;
    int8_t yawState;
    for (;;) {
        // wait indefinatly untill update is called
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY); // notify action with: xTaskNotifyGive(servoTaskHandle);
        pitchState = 1;
        yawState = 1;
        // Serial.printf("HWM=%u\n", uxTaskGetStackHighWaterMark(NULL));
        // Serial.println("servo task alive");
        while (pitchState != 0 || yawState != 0) {
            pitchState = pitchServo.servo_update();
            yawState = yawServo.servo_update();
            vTaskDelay(pdMS_TO_TICKS(1));
        }
    }
}

void task_run_esc(void *pvParameters) {
    for (;;) {
        escStatus_t currentStatus = esc.ESC_loop();
        if (currentStatus == ESC_STOPPED || currentStatus == ESC_ALARM) {
            // do nothing
        } else if (currentStatus == ESC_DISABLED) {
            datastore.alarms.timeout = true;  // set timeout alarm if esc is disabled or stopped
        } else {                              // motor assumed running, update motor seconds counter
            datastore.alarms.timeout = false; // clear timeout alarm if esc is running
            if (millis() - lastMotorCountTime_mS >= 1000) {
                lifeCounters.motorSeconds++;
                lastMotorCountTime_mS = millis();
            }
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void task_print_data(void *pvParameters) {
    for (;;) {
        datastore.sensors.timestamp_mS = millis();

        update_json(datastore);
        // Serial.printf("Remaining stack words (print): %u\n", uxTaskGetStackHighWaterMark(NULL));
        vTaskDelay(pdMS_TO_TICKS(959)); // at 1000, prints are 1041 mS apart, so removing 41mS from delay
    }
}

void task_update_datastore(void *pvParameters) {
    for (;;) {
        datastore.status.prog_state = sm.get_state();
        datastore.status.fan_state = esc.get_status();

        datastore.outputs.fan_speed = esc.get_current_throttle();
        datastore.outputs.yaw_servo_pos = yawServo.get_position();
        datastore.outputs.pitch_servo_pos = pitchServo.get_position();
        datastore.outputs.dummy_load_state = gen.load_state;
        datastore.outputs.smoothing_cap_state = gen.smooth_state;

        datastore.commands.fan_target = esc.get_throttle_target();
        datastore.commands.yaw_servo_target = yawServo.get_target();
        datastore.commands.pitch_servo_target = pitchServo.get_target();

        //   datastore.alarms.overacc;    // these are all updated in the generator task, so no need to update them here
        //  datastore.alarms.overspeed;
        //  datastore.alarms.overvolt;
        //  datastore.alarms.timeout;     // updated by ESC task, so no need to update here

        //  datastore.sensors.atmos_humid_pc;  // updated by sensor task, so no need to update here
        // datastore.sensors.atmos_temp_C;
        // datastore.sensors.atmos_pressure_Pa;

        //   datastore.sensors.dP_pressure_Pa;    // updated in sensor task, so no need to update here
        //  datastore.sensors.dP_airspeed_m_s;
        //  datastore.sensors.dP_dense_gk_m3;
        //   datastore.sensors.dP_sense_V;

        //   datastore.sensors.gen_acc_dHz_s;   // updated by generator task, so no need to update here
        //   datastore.sensors.gen_freq_hz;
        //   datastore.sensors.gen_volts_V;

        //   datastore.sensors.timestamp_mS = millis();  // updated in sensor task, so no need to update here

        datastore.lifetime.gen_rotations = lifeCounters.generatorRotations + lifeRecall.generatorRotations;
        datastore.lifetime.motor_hours = float(lifeCounters.motorSeconds + lifeRecall.motorSeconds) / 3600.0f;
        datastore.lifetime.yaws_cmd = lifeCounters.yawsCommanded + lifeRecall.yawsCommanded;
        datastore.lifetime.pitches_cmd = lifeCounters.pitchCommanded + lifeRecall.pitchCommanded;

        // Serial.printf("Remaining stack words (print): %u\n", uxTaskGetStackHighWaterMark(NULL));
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

#define GENERATOR_ADC_PIN ADS1115_COMP_0_GND
#define DP_SENSOR_ADC_PIN ADS1115_COMP_1_GND

void task_manage_generator(void *pvParameters) {
    for (;;) {
        datastore.sensors.gen_freq_hz = gen.get_frequency();
        //  datastore.sensors.gen_volts_V = gen.sample_generator();
        datastore.sensors.gen_volts_V = ADC.readChannel(GENERATOR_ADC_PIN) + GEN_VOLTAGE_OFFSET; // new line to use i2c external ADC for generator voltage reading
        datastore.sensors.gen_acc_dHz_s = gen.calculate_accelleration();

        lifeCounters.generatorRotations += gen.get_pulse_accumulator(); //
        gen.reset_pulse_accumulator();                                  // reset the accumulator after reading it

        // safety check for generator overspeed, overvoltage, and overaccelleration. If any of these are exceeded then the ESC is cut off and the fan is stopped.
        // int16_t motor_cutout = 0;
        datastore.alarms.overacc = gen.accelleration_limiter(datastore.sensors.gen_acc_dHz_s);
        datastore.alarms.overspeed = gen.speed_limiter(datastore.sensors.gen_freq_hz);
        datastore.alarms.overvolt = gen.voltage_limiter(datastore.sensors.gen_volts_V);

        if (datastore.alarms.overacc || datastore.alarms.overspeed || datastore.alarms.overvolt) {
            esc.esc_alarm();
        }

        leds.voltage_to_led_display(datastore.sensors.gen_volts_V);
        //  Serial.printf("Remaining stack words (print): %u\n", uxTaskGetStackHighWaterMark(NULL));
        vTaskDelay(pdMS_TO_TICKS(990));
    }
}

void task_sample_sensors(void *pvParameters) {
    for (;;) {
        // get ambient temperature, pressure, humidity from BME280 sensor
        sensors_event_t temp_event, pressure_event, humidity_event;
        bme_temp->getEvent(&temp_event);
        bme_pressure->getEvent(&pressure_event);
        bme_humidity->getEvent(&humidity_event);

        datastore.sensors.atmos_temp_C = temp_event.temperature;
        datastore.sensors.atmos_pressure_Pa = pressure_event.pressure * 100; // convert hPa to Pa
        datastore.sensors.atmos_humid_pc = humidity_event.relative_humidity;

        // get differential pressure from pitot tube sensor
        // float sensor_voltage = pitot.sample_sensor_V();
        float sensor_voltage = ADC.readChannel(DP_SENSOR_ADC_PIN);
        datastore.sensors.dP_sense_V = sensor_voltage;
        // Calculate airspeed from measured values
        datastore.sensors.dP_pressure_Pa = pitot.calc_diff_pressure_LIN(sensor_voltage);
        datastore.sensors.dP_dense_gk_m3 = pitot.calculate_air_density(datastore.sensors.atmos_pressure_Pa, datastore.sensors.atmos_temp_C, datastore.sensors.atmos_humid_pc);
        datastore.sensors.dP_airspeed_m_s = pitot.calculate_airspeed(datastore.sensors.dP_pressure_Pa, datastore.sensors.dP_dense_gk_m3);

        datastore.sensors.timestamp_mS = millis();

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

// Datastore should be the source of truth, so this will contain the total values. lifeCounters contains the accumilated values since the last write to persistant memory
/*

memory -> persistant data containing calibration & security data.
lifeLog -> persistant data containing lifetime logging data

datastore -> global data "source of truth" for all sensor and state data
lifeCounters -> local accumilated data since last write to persistant memory
lifeRecall -> last recalled persistant data from memory

Lifetime stats displayed to user via jsonReporter -> datastore.lifetime = lifeRecall + lifeCounters


*/

void task_update_lifelog(void *pvParameters) {
    for (;;) {
        // logData_t stats = lifeLog.return_current_log();   // return current log from RAM (do we even need to do this? Should already have been recalled to lifeRecall at startup)
        logData_t stats;                                                          // create a new logData_t structure to hold the updated stats
        stats.motorSeconds = lifeCounters.motorSeconds + lifeRecall.motorSeconds; //
        lifeCounters.motorSeconds = 0;                                            // reset global lifecounter.

        stats.generatorRotations = lifeCounters.generatorRotations + lifeRecall.generatorRotations;
        lifeCounters.generatorRotations = 0; // reset global lifecounter.

        stats.yawsCommanded = lifeCounters.yawsCommanded + lifeRecall.yawsCommanded;
        lifeCounters.yawsCommanded = 0; // reset global lifecounter.

        stats.pitchCommanded = lifeCounters.pitchCommanded + lifeRecall.pitchCommanded;
        lifeCounters.pitchCommanded = 0; // reset global lifecounter.

        lifeLog.write_persistant_log(&stats);
        lifeCounters = {}; // reset global counters

        lifeRecall = lifeLog.recall_log_from_mem(); // recall the latest log from persistant memory to update the global copy of the latest log

        if (stats == lifeRecall) {
            error.json_error("info", "lifetime stats saved to persistant memory");
        } else {
            error.json_error("error", "Error saving to persistant memory");
        }
        // error.json_error("info", "lifetime stats saved to persistant memory");

        vTaskDelay(pdMS_TO_TICKS(600000)); // // for testing -> 10 minsupdate every ~30 minutes //  LOGGING_PERIOD_mS
    }
}
