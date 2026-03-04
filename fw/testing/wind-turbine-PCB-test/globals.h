#pragma once

//#include <SPI.h>
#include <Wire.h>
#include <Adafruit_BME280.h>
#include <SparkFun_I2C_Mux_Arduino_Library.h>
#include <Adafruit_BME280.h>
#include <ms4525do.h>  // airspeed sensor
#include <autoDelay.h>
#include <ArduinoJson.h>
#include <Servo.h>

#include <ledObject.h>

// hardware definitions
// digital pins
// input pin / interrupt
const int COMPARATOR_INTERRUPT_PIN = 2;
// output pins
const int LOAD_ENABLE_PIN = 4;
const int YAW_PIN = 5;
const int PITCH_PIN = 6;
const int CAP_ENABLE_PIN = 7;
const int ESC_ENABLE_PIN = 8;
const int ESC_SPEED_PPM_PIN = 9;
const int I2C_RESET_PIN = 13;
// led pins
const int YELLOW_LED_PIN = 10;
const int GREEN_LED_PIN = 11;
const int BLUE_LED_PIN = 12;
const int RED_LED_PIN = A2;

const int OUTPUT_PINS[] = { LOAD_ENABLE_PIN, YAW_PIN, PITCH_PIN, CAP_ENABLE_PIN, ESC_ENABLE_PIN, ESC_SPEED_PPM_PIN, I2C_RESET_PIN };

// LED pins managed by ledObject libary

// analog input pins
const int GENERATOR_VOLTAGE_SENSE_PIN = A0;

// Unused hardware pins
const int GPIO_1 = 3;
//const int GPIO_2 = 13;
const int GPIO_3 = A7;
const int AI_1 = A1;
const int AI_2 = A3;
const int AI_3 = A6;

// i2c


// ESC consts
Servo esc;
const int ESC_MAX_PULSE_WIDTH = 2000;
const int ESC_MIN_PULSE_WIDTH = 1000;
const int ESC_UPPER_LIMIT = 180;
const int ESC_LOWER_LIMIT = 0;

// Servos
Servo yawServo;
Servo pitchServo;
const int MAX_SERVO_PULSE_WIDTH = 2300;  //milliseconds
const int MIN_SERVO_PULSE_WIDTH = 700;   //milliseconds



// Object Definitions
autoDelay sampleDelay;
autoDelay printDelay;
autoDelay testDelay;

ledObject LEDS[4] = { ledObject(BLUE_LED_PIN), ledObject{ GREEN_LED_PIN }, ledObject(YELLOW_LED_PIN), ledObject(RED_LED_PIN) };

QWIICMUX i2cMux;

// Environment Sensing
Adafruit_BME280 bme;  // use I2C interface
Adafruit_Sensor *bme_temp = bme.getTemperatureSensor();
Adafruit_Sensor *bme_pressure = bme.getPressureSensor();
Adafruit_Sensor *bme_humidity = bme.getHumiditySensor();

float ambient_temp = 0;
float ambient_press = 0;
float ambient_humid = 0;

/* 
* An MS4525DO object
*/
bfs::Ms4525do pitot_A(&Wire, 0x28, 1.0f, -1.0f);
//bfs::Ms4525do pitotTwo(&Wire, 0x28, 1.0f, -1.0f);
const float PRESSURE_PA_OFFSET = 164.66;  //pascals, this is the reading from the sensor in still air
const float DENSITY_AIR = 1.20;           //kg/m3
const float K = 1.00;                     //calibration coefficient for the pitot tube
const float pitot_offset = -15.5;

float avg_air_speed_one = 0;
float current_air_speed_one = 0;
int avg_count = 0;
const int NUM_AVERAGES = 10;
float air_speeds_one[NUM_AVERAGES];

//float avg_air_speed_two = 0;
//float current_air_speed_two = 0;
//float air_speeds_two[NUM_AVERAGES];

// Generator & Voltage Sensing
float adc_max = 0;

uint16_t busA_I_adc = 0;

struct analogData_t {
  int32_t adcVal;
  float voltage;
};

analogData_t busA_data;
float voltage_correction = 0.02;

// Generator Frequency Detection

volatile bool have_detected = false;
volatile uint32_t rising_edge_us = 0;
volatile uint32_t previous_rising_edge_us = 0;
volatile uint32_t duration = 0;
volatile uint16_t pulsecount = 0;
uint32_t _duration; // buffered value to avoid mid interrupt calculations
float generator_frequency = 0;


#include "esc.h"
#include "pitot_functions.h"
#include "generator.h"
#include "i2c_utils.h"
#include "data_reporting.h"