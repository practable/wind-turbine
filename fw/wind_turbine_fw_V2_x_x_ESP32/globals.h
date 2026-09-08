/*  globals.h
      Define all user set values, global constants, global vars, included libraries and global objects

      Imogen Heard
      21/03/2025
*/

#pragma once
#pragma "Use ESP32 Version 2.x.x"

// Imported Libraries
#include <ArduinoJson.h>  // installed version 6.21.5 [Arduino Library Manager]
#include <ledObject.h>
#include <autoDelay.h>
//#include <SPI.h>
#include <Wire.h>
//#include <SparkFun_I2C_Mux_Arduino_Library.h>
#include <Adafruit_BME280.h>
//#include <ms4525do.h>  // airspeed sensor
//#include <Servo.h>
//#include <ESP32Servo.h>
#include <servoESP32.h>
#include <ADS1115_WE.h>  // i2c ADC





// Included Libraries
#include "secretObject.h"
#include "persistantLog.h"

// Included Headers (Called from within any JSON-state-machine header or class)


// JSON-state-machine headers & libraries (Must be included in this order)
#include "stateConfig.h"  // must always be first as jsonConfig uses variables within
#include "jsonConfig.h"
#include "jsonMessenger.h"  // jsonMessenger also relies on variables desifined in jsonConfig
#include "cmds.h"           // must be after jsonConfig.h but before states.h
// stateMachine is defined at the end of this file, as it needs access to all globals

// Program Attributes
#define EXPERIMENT_NAME "wind-turbine-ESP32"
#define FIRMWARE_VERSION "2.0.0"
#define DEVELOPER "Imogen-Wren"





// Hardware Definitions
// Interrupt Pins
// On ESP32 all input pins can be used as interrupts
// ESP32 Pins & IOs
//      name   num  // [x] used?  Description
#define GPIO36 36  // [x]        Input only (VP)
#define GPIO39 39  // []         Input only (VN)
#define GPIO34 34  // [x]         Input only
#define GPIO35 35  // [x]         Input only
#define GPIO32 32  // [x]         ADC, RTC       PWM GOOD
#define GPIO33 33  // [x]         ADC, RTC       PWM GOOD
#define GPIO25 25  // []-         DAC1, ADC     GOOD FOR PWM
#define GPIO26 26  // []-         DAC2, ADC     GOOD FOR PWM
#define GPIO27 27  // [x]         ADC            GOOD FOR PWM
#define GPIO14 14  // [x]         ADC, HSPI CLK
#define GPIO12 12  // [x]         ADC, HSPI MISO (boot strapping pin)   AVOID -> flash voltage selection
#define GPIO13 13  // [x]         ADC, HSPI MOSI
#define GPIO15 15  // [x]         ADC, HSPI CS (boot strapping pin)      AVOID -> bootstrapping
#define GPIO2 2    // [x]         ADC, boot strapping pin, onboard LED   AVOID -> bootstrapping
#define GPIO4 4    // [x]         ADC                                    AVOID ??
#define GPIO16 16  // []         UART2 RX
#define GPIO17 17  // [x]         UART2 TX
#define GPIO5 5    // [x]         VSPI CS                                AVOID 6-11 -> internal flash  AVOID USING PWM/SERVO
#define GPIO18 18  // []         VSPI CLK                                   AVOID USING PWM/SERVO
#define GPIO19 19  // [x]         VSPI MISO                                      AVOID USING PWM/SERVO
#define GPIO21 21  // [x]         I2C SDA
#define GPIO22 22  // [x]         I2C SCL
#define GPIO23 23  // [x]         VSPI MOSI                                   AVOID USING PWM/SERVO

#define GPIO1 1  // UART0 TX (programming / serial)
#define GPIO3 3  // UART0 RX (programming / serial)

#define GPIO0 0  // Boot button, strapping pin

#define SDA 21  // 27
#define SCL 22  //26

#define SDA_DEPREC 27  // 21  // pin conflicts with GPIO 19, so not used for i2c, but set as INPUT for high impedence so MAIN and SPARE i2c can be shorted together to allow use of i2c header terminal blocks
#define SCL_DEPREC 26  //22

// input pin / interrupt
const int COMPARATOR_INTERRUPT_PIN = GPIO36;
// output pins
const int LOAD_ENABLE_PIN = GPIO4;
const int YAW_PIN = GPIO2;     // strapping pin but this use should be fine
const int PITCH_PIN = GPIO15;  // strapping pin but should be fine
const int CAP_ENABLE_PIN = GPIO14;
const int ESC_ENABLE_PIN = GPIO13;
const int ESC_SPEED_PPM_PIN = GPIO25;  // GPIO25;// GPIO19; // WORKS GPIO25;  //GPIO19;
const int INPUT_ONLY_MASK_PIN = GPIO19;
//const int I2C_RESET_PIN = GPIO23; depreciated
//const int I2C_MUX_PWR_PIN = GPIO32;

const int OUTPUT_PINS[] = { LOAD_ENABLE_PIN, CAP_ENABLE_PIN, ESC_ENABLE_PIN};   // all these pins are used for servo YAW_PIN, PITCH_PIN, ESC_SPEED_PPM_PIN };  // array to allow looping through o/p pins


// LED / Indicators
//#define LED_BUILTIN 13
const int BLUE_LED_PIN = GPIO33;    // Used as visible UI element, flashes when CMD received
const int GREEN_LED_PIN = GPIO17;   // Power generation level indicator
const int YELLOW_LED_PIN = GPIO12;  // Power generation level indicator
const int RED_LED_PIN = GPIO5;      // CHANGED DUE TO i2C ERROR GPIO5;   GPIO16;   // Power generation level indicator
// LED pins will all be treated as ledObject::LEDS

// analog input pins
const int GENERATOR_VOLTAGE_SENSE_PIN = GPIO34;
const int dP_VOLTAGE_SENSE_PIN = GPIO35;
// set these to high impedience but actual measurements are taken by external ADC
const int GENERATOR_VOLTAGE_SENSE_ADC = ADS1115_COMP_0_GND;
const int dP_VOLTAGE_SENSE_ADC = ADS1115_COMP_1_GND;




// Unused hardware pins
//const int GPIO_1 = 3;
//const int GPIO_2 = 13;

//const int AI_1 = A1;
//const int AI_2 = 36;
//const int AI_3 = 39;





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
#define EEPROM_ADDRESS 0xFF  // EEPROM location for calibration data if required

// Debugging
#define DEBUG_STATES false
#define DEBUG_STATE_MACHINE false



// Object Declaration (+ associated global vars)
// Indicator LEDs
ledObject LEDS[4] = { ledObject(BLUE_LED_PIN), ledObject(GREEN_LED_PIN), ledObject(YELLOW_LED_PIN), ledObject(RED_LED_PIN) };

// Typedef for accessing LEDS[x] in a more user friendly way LEDS[LED_BLUE].turnOn(); etc
typedef enum {
  LED_BLUE,
  LED_GREEN,
  LED_YELLOW,
  LED_RED
} ledDef_t;

//trackRAM ram;

// jsonMessenger Object to handle incoming Serial JSON commands
jsonMessenger jsonRX;  // create a jsonMessenger object to handle commands received over Serial connection
// Delay Objects
autoDelay sampleDelay;
autoDelay v_sampleDelay;  // we want to sample the voltage input at a different rate to everything else
autoDelay printDelay;
autoDelay logDelay;
// i2C Mux
//QWIICMUX i2cMux;
//uint8_t BME_port = 0;
//uint8_t pitot_port = 1;
// Environment Sensing
Adafruit_BME280 bme;  // use I2C interface
Adafruit_Sensor *bme_temp = bme.getTemperatureSensor();
Adafruit_Sensor *bme_pressure = bme.getPressureSensor();
Adafruit_Sensor *bme_humidity = bme.getHumiditySensor();

#define I2C_ADDRESS 0x48

ADS1115_WE adc = ADS1115_WE(I2C_ADDRESS);



// i2c External Controller

#define PACKET_HEADER 0xAA
#define I2C_SERVICE_ADDR 0x55

struct __attribute__((packed)) sensorData_t {
  uint32_t timestamp;
  float temp_degC;
  float pressure_hPa;
  float humidity_pc;
  float altitude_m;
};

struct __attribute__((packed)) packet_t {
  uint8_t header;
  sensorData_t data;
};

sensorData_t sensorData;


packet_t packet;

uint16_t i2c_attempts = 0;

// SecretObject
secretObject memory;

// Lifetime Logging
persistantLog lifeLog;

const uint32_t memory_update_period_mins = 10;  // if any changes to lifeCounters, saved and updated at this time

// Structure to save the lifetime useage stats for the system
// why not just do this inside the library itself?
// because that is more complex I think
//struct lifeCounters_t {
//  uint32_t motorSeconds;
//  uint32_t generatorRotations;
//  uint16_t yawsCommanded;
//  uint16_t pitchCommanded;
//};

logData_t lifeCounters;  // global (local, outside library accumilators that are written to memory once every period)
//lifeCounters_t recalledLifeCounters;  // the last version saved in memory - probably dont need this as library will retain a copy anyway
uint32_t motorMillis = 0;  // used for timing when motor was started for various timeout purposes
uint32_t lastMotorCountTime_mS = 0;
volatile uint32_t gen_rotations = 0;  // volatile can be updated within ISR then periodically updated and added to generator rotations. User interface needs the recalled value + this value


// Airspeed Sensor MS4525DO object
//bfs::Ms4525do pitot_A(&Wire, 0x28, 1.0f, -1.0f);
//bfs::Ms4525do pitotTwo(&Wire, 0x28, 1.0f, -1.0f);
//const float PRESSURE_PA_OFFSET = 164.66;  //pascals, this is the reading from the sensor in still air
const float DENSITY_AIR = 1.20;  //kg/m3
const float K = 1.00;            //calibration coefficient for the pitot tube
//const float pitot_offset = -15.5;

float avg_air_speed_one = 0;
float current_air_speed_one = 0;
int avg_count = 0;
const int NUM_AVERAGES = 10;
float air_speeds_one[NUM_AVERAGES];


// ESC consts
servoESP32 esc;
const int ESC_MAX_PULSE_WIDTH = 2000;
const int ESC_MIN_PULSE_WIDTH = 1000;
const int ESC_UPPER_LIMIT = 180;
const int ESC_LOWER_LIMIT = 0;
const uint32_t FAN_TIMEOUT_S = 300;   // 5 mins
const uint32_t ESC_TIMEOUT_S = 7200;  //2 hours

const float fan_speed_max = 90;
const float fan_speed_min = 0;
const float fan_speed_bump = 80;
const uint32_t bump_time_mS = 500;

// Example of state enum, can be more useful than bools as easily expanded to additional states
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

escStatus_t escStatus = ESC_DISABLED;

float fan_speed_target = 0;
float fan_speed_current = 0;
uint32_t bump_start_time = 0;
uint32_t esc_active_time_mS = 0;

// Servos
servoESP32 yawServo;
servoESP32 pitchServo;
const int MAX_SERVO_PULSE_WIDTH = 2500;  //milliseconds
const int MIN_SERVO_PULSE_WIDTH = 700;   //milliseconds

const float yaw_servo_min = 0;
const float yaw_servo_max = 180;
const float pitch_servo_min = 0;
const float pitch_servo_max = 180;

float yaw_servo_pos = yaw_servo_min;
float pitch_servo_pos = pitch_servo_min;

float yaw_servo_target = yaw_servo_pos;
float pitch_servo_target = pitch_servo_pos;


struct analogData_t {
  int32_t adcVal;
  float voltage;
};

// dP sensor (voltage) sensing
analogData_t dP_sense_data;

// Calculated values from dP and BME sensors
float diff_pressure_Pa;
float air_density_kg_m3;
float airspeed_m_s;


// Generator & Voltage Sensing
const int GEN_PULSES_PER_REVOLUTION = 1;
float adc_max = 0;
uint16_t busA_I_adc = 0;

const float LOW_LEVEL_INDICATOR = 0.8;
const float MID_LEVEL_INDICATOR = 1.5;
const float HIGH_LEVEL_INDICATOR = 2.0;



analogData_t gen_sense_data;

const float voltage_correction = 0.00;

// Generator Frequency Detection
volatile bool have_detected = false;
//volatile uint32_t rising_edge_us = 0;
volatile uint32_t previous_rising_edge_us = 0;
volatile uint32_t duration = 0;
volatile uint16_t pulsecount = 0;
volatile uint16_t pulse_for_rot_count = 0;
uint32_t _duration;  // buffered value to avoid mid interrupt calculations
float generator_frequency = 0;

bool smooth_state = false;
bool load_state = false;

// New values for i2c ADC

ADS1115_MUX ADC_IN[4] = {
  ADS1115_COMP_0_GND,
  ADS1115_COMP_1_GND,
  ADS1115_COMP_2_GND,
  ADS1115_COMP_3_GND
};








// Sampling Vars
bool streaming_active = true;
bool snapshop_active = false;
uint16_t snapshot_timer_mS = 25000;
uint32_t snapshot_starttime_mS;

#define SAMPLE_DELAY_OFFSET 0  // offset in mS

uint16_t sampleRate_Hz = INIT_SAMPLE_RATE_Hz;
//uint32_t sampleDelay_mS = uint32_t(1000 / sampleRate_Hz) - 4;  // added -5 to make the delay just a little shorter, and ensure we get all samples in before they are sent.
uint32_t sampleDelay_mS = uint32_t(1E3 / sampleRate_Hz) - SAMPLE_DELAY_OFFSET;  //
// The function will stop sampling once buffer it full, so this should make more consistant outputs



uint16_t print_rate_Hz = INIT_PRINT_RATE_Hz;
uint32_t print_delay_mS = uint32_t(1000 / print_rate_Hz);

uint8_t num_samples_req = uint8_t(sampleRate_Hz / print_rate_Hz);  // Number of samples required to collect between each print cycle



#define DATA_ARRAY_SIZE 2

uint32_t timestamp_array[DATA_ARRAY_SIZE];
float ambient_temp[DATA_ARRAY_SIZE];
float ambient_press[DATA_ARRAY_SIZE];
float ambient_humid[DATA_ARRAY_SIZE];

void init_arrays() {
  for (int i = 0; i < DATA_ARRAY_SIZE; i++) {
    timestamp_array[i] = 0;
    ambient_temp[i] = 0;
    ambient_press[i] = 0;
    ambient_humid[i] = 0;
  }
}

int16_t samples_written = 0;


uint8_t sensors_present = 0;  // used as guard to lock out sensor calls if sensors do not work

// Include headers that need to pull from globals right at the end
// Include headers that stateMachine needs before stateMachine
#include "adc_utils.h"
#include "generator.h"
#include "jsonReporter.h"
#include "i2c_utils.h"
#include "utilityFunctions.h"
#include "esc.h"
#include "pitot.h"
#include "dP_sensor.h"


#include "stateMachine.h"  // State machine pulls from globals and headers describing hardware functions
