

#pragma once

#ifndef tasks_h
#define tasks_h

#include "globals.h"

void setup_x_tasks();
// task prototypes for RTOS
void task_enqueue_command(void *pvParameters);
void task_dequeue_command(void *pvParameters);
void task_run_statemachine(void *pvParameters);
void task_run_servos(void *pvParameters);
void task_run_esc(void *pvParameters);
void task_print_data(void *pvParameters);
void task_update_datastore(void *pvParameters);
void task_manage_generator(void *pvParameters);
void task_sample_sensors(void *pvParameters);

void task_update_lifelog(void *pvParameters);

#endif