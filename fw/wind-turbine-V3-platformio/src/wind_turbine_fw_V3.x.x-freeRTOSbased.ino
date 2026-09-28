/*   freeRTOS Queueing Function for jsonMessenger

Whenver a message is recieved from jsonMessenger, it is added to a queue in freeRTOS.
Seperate task unpacks data from queue and actions state

 Imogen Wren
 15/06/2026

*/

#include "globals.h"
#include <stdint.h>

void setup() {
    WiFi.mode(WIFI_OFF); // disable wifi & bluetooth periferals
    btStop();
    Serial.begin(115200);
    delay(2000);

    print_program_info();

    // Set up memory and logging
    memory.mem_begin();
    memory.get_cal(); // no cal or settings for this experiment (yet) but treat get_cal as init function
    lifeLog.init_log();
    // Create the queue which will have <QueueElements> number of elements, each of size `message_t` and pass the address to <QueueHandle>.
    QueueHandle = xQueueCreate(QueueElements, sizeof(jsonStateData_t));

    // Check if the queue was successfully created
    if (QueueHandle == NULL) {
        Serial.println("Queue could not be created. Halt.");
        while (1) {
            delay(1000); // Halt at this point as is not possible to continue
        }
    }

    //  Set up tasks to run independently.                                                  // typical statck assignment = 2048
    xTaskCreate(task_enqueue_command, "Task Enqueue Command", 4096, NULL, 2, NULL); // 8192 working stacksize // (functionName, humanName, stacksize, parameter, priority (0-3), task handle)
    xTaskCreate(task_dequeue_command, "Task Dequeue Command", 4096, NULL, 1, NULL); // (functionName, humanName, stacksize, parameter, priority (0-3), task handle)
    xTaskCreate(task_run_statemachine, "Task Run State Machine", 4096, NULL, 1, NULL);
}

void loop() {
    // loop free to do other work
    // leds.voltage_to_led_display(3.0);
    delay(1000);
    // Serial.print(yawServo.servoTarget);
    // Serial.printf("Remaining stack words (loop): %u\n", uxTaskGetStackHighWaterMark(NULL));
}

void normal_setup() {
    WiFi.mode(WIFI_OFF); // disable wifi & bluetooth periferals
    btStop();
    Serial.begin(115200);
    delay(2000);
    Wire.begin();
    print_program_info();
    // jsonRX.jsonBegin();
    pinMode(SDA_DEPREC, INPUT); // only do this if tieing i2c bus' together.
    pinMode(SCL_DEPREC, INPUT); // only do this if tieing i2c bus' together.
    esc.setup_ESC();

    yawServo.attach(YAW_PIN, MIN_SERVO_PULSE_WIDTH, MAX_SERVO_PULSE_WIDTH);
    pitchServo.attach(PITCH_PIN, MIN_SERVO_PULSE_WIDTH, MAX_SERVO_PULSE_WIDTH);

    yawServo.set_position(yaw_servo_min);
    pitchServo.set_position(pitch_servo_min);

    ADC.setup_ADC();

    if (!bme.begin()) {
        Serial.println(F("Could not find a valid BME280 sensor, check wiring!"));
        while (1)
            delay(10);
    }

    leds.leds_init();

    gen.begin();            // setup generator class
    gen.enable_load();      // enable load on generator
    gen.enable_smoothing(); // enable smoothing capacitor
    gen.setup_pulse_counter();

    // Set up memory and logging
    memory.mem_begin();
    memory.get_cal(); // no cal or settings for this experiment (yet) but treat get_cal as init function
                      //   lifeLog.init_log();

    // Create the queue which will have <QueueElements> number of elements, each of size `message_t` and pass the address to <QueueHandle>.
    QueueHandle = xQueueCreate(QueueElements, sizeof(jsonStateData_t));

    // Check if the queue was successfully created
    if (QueueHandle == NULL) {
        Serial.println("Queue could not be created. Halt.");
        while (1) {
            delay(1000); // Halt at this point as is not possible to continue
        }
    }

    //  Set up tasks to run independently.                                                  // typical statck assignment = 2048
    xTaskCreate(task_enqueue_command, "Task Enqueue Command", 4096, NULL, 2, NULL); // 8192 working stacksize // (functionName, humanName, stacksize, parameter, priority (0-3), task handle)
    xTaskCreate(task_dequeue_command, "Task Dequeue Command", 4096, NULL, 1, NULL); // (functionName, humanName, stacksize, parameter, priority (0-3), task handle)
    xTaskCreate(task_run_statemachine, "Task Run State Machine", 4096, NULL, 1, NULL);
    xTaskCreate(task_run_servos, "Task Run Servos", 4096, NULL, 2, &servoTaskHandle); // was working at 2048 high priority as need to update quickly?
    xTaskCreate(task_run_esc, "Task Run ESC", 2048, NULL, 2, NULL);                   // was working at 2048
    xTaskCreate(task_print_data, "Task Print Data", 4096, NULL, 1, NULL);
    xTaskCreate(task_update_datastore, "Task Update Datastore", 2048, NULL, 2, NULL);
    xTaskCreate(task_manage_generator, "Task Manage Generator", 2048, NULL, 2, NULL);
    xTaskCreate(task_sample_sensors, "Task Sample Sensors", 2048, NULL, 2, NULL);
    xTaskCreate(task_update_lifelog, "Task Update Lifelog", 2048, NULL, 1, NULL);

    // Now the task scheduler, which takes over control of scheduling individual tasks, is automatically started.
    xTaskNotifyGive(servoTaskHandle); // make sure servo task starts
}