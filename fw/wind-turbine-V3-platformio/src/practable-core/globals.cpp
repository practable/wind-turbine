
#include "globals.h"

const float adc_Vref = 3.3;

QueueHandle_t QueueHandle;
const int QueueElements = 10;
const jsonStateData_t emptyData = {stateDef_t::STATE_NULL, dataTypes_t::EMPTY, 0, 0, 0.0, false, "", "", false};
jsonStateData_t nextState_data = emptyData;

TaskHandle_t servoTaskHandle = NULL;

// Object Declaration (+ associated global vars)
// Indicator LEDs
// ledObject LEDS[4] = { ledObject(BLUE_LED_PIN), ledObject(GREEN_LED_PIN), ledObject(YELLOW_LED_PIN), ledObject(RED_LED_PIN) };
ledCtrl leds(BLUE_LED_PIN, GREEN_LED_PIN, YELLOW_LED_PIN, RED_LED_PIN);

// jsonMessenger Object to handle incoming Serial JSON commands
jsonMessenger jsonRX; // create a jsonMessenger object to handle commands received over Serial connection

// stateMachine Object now handles all state machine transitions
stateMachine sm;

// JSON error reporting
jsonError error;

//  generator handles all calculations based on generator voltage and frequency
generator gen(GENERATOR_V_PIN, adc_Vref, GENERATOR_PULSE_PIN, LOAD_ENABLE_PIN, CAP_ENABLE_PIN);

// ESC consts
ESC esc(ESC_SPEED_PPM_PIN, ESC_ENABLE_PIN);
// const int ESC_MAX_PULSE_WIDTH = 2000;
// const int ESC_MIN_PULSE_WIDTH = 1000;
// const int ESC_UPPER_LIMIT = 180;
// const int ESC_LOWER_LIMIT = 0;
// const uint32_t FAN_TIMEOUT_S = 300;   // 5 mins
// const uint32_t ESC_TIMEOUT_S = 7200;  //2 hours

// ADC
// ADS1115_WE adc; = ADS1115_WE(I2C_ADDRESS);
adc ADC; //

// dP sensor
dP_sensor pitot(DP_SENSOR_PIN, adc_Vref);

// BME
Adafruit_BME280 bme; //
Adafruit_Sensor *bme_temp = bme.getTemperatureSensor();
Adafruit_Sensor *bme_pressure = bme.getPressureSensor();
Adafruit_Sensor *bme_humidity = bme.getHumiditySensor();

const float fan_speed_max = FAN_SPEED_MAX;
const float fan_speed_min = 0;
const float fan_speed_bump = FAN_BUMP_SPEED;
const uint32_t bump_time_mS = 500;

// escStatus_t escStatus = ESC_DISABLED;

float fan_speed_target = 0;
float fan_speed_current = 0;
uint32_t bump_start_time = 0;
uint32_t esc_active_time_mS = 0;

// Servo Stuff
servoESP32 yawServo;
servoESP32 pitchServo;
const int MAX_SERVO_PULSE_WIDTH = 2500; // milliseconds
const int MIN_SERVO_PULSE_WIDTH = 700;  // milliseconds

const float yaw_servo_min = YAW_MIN;
const float yaw_servo_max = YAW_MAX;
const float pitch_servo_min = PITCH_MIN;
const float pitch_servo_max = PITCH_MAX;

float yaw_servo_pos = yaw_servo_min;
float pitch_servo_pos = pitch_servo_min;

float yaw_servo_target = yaw_servo_pos;
float pitch_servo_target = pitch_servo_pos;

extern const float GEN_VOLTAGE_OFFSET = -0.025;

instrumentData_t datastore{};

// SecretObject
secretObject memory;

// Lifetime Logging this represents the actual memory object that is written to and read from
persistantLog lifeLog;

uint32_t lastMotorCountTime_mS; // global to track time since last motor count for lifetime logging

logData_t lifeCounters; // global (local, outside library accumilators that are written to memory once every period)

logData_t lifeRecall; // recalled data from persistant memory (this already exists local to library, why not just use that?)