#pragma once

//#include <SPI.h>
#include <Wire.h>
#include <Adafruit_BME280.h>
#include <SparkFun_I2C_Mux_Arduino_Library.h>
#include <Adafruit_BME280.h>
#include <ms4525do.h>   // airspeed sensor
#include <autoDelay.h>
#include <ArduinoJson.h>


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
const int FAN_ENABLE_PIN = 8;
const int FAN_SPEED_PPM_PIN = 9;
const int I2C_RESET_PIN = 13;
// led pins
const int YELLOW_LED_PIN = 10;
const int GREEN_LED_PIN = 11;
const int BLUE_LED_PIN = 12;
const int RED_LED_PIN = A2;

const int OUTPUT_PINS[] = { LOAD_ENABLE_PIN, YAW_PIN, PITCH_PIN, CAP_ENABLE_PIN, FAN_ENABLE_PIN, FAN_SPEED_PPM_PIN, I2C_RESET_PIN };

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



// Object Definitions
autoDelay sampleDelay;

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
bfs::Ms4525do pitotOne;
bfs::Ms4525do pitotTwo;
const float PRESSURE_PA_OFFSET = 164.66;  //pascals, this is the reading from the sensor in still air
const float DENSITY_AIR = 1.20;           //kg/m3
const float K = 1.00;                     //calibration coefficient for the pitot tube

float avg_air_speed_one = 0;
float current_air_speed_one = 0;
int avg_count = 0;
const int NUM_AVERAGES = 10;
float air_speeds_one[NUM_AVERAGES];

float avg_air_speed_two = 0;
float current_air_speed_two = 0;
float air_speeds_two[NUM_AVERAGES];

#include "pitot_functions.h"
#include "fan_control.h"
#include "generator.h"
#include "i2c_utils.h"