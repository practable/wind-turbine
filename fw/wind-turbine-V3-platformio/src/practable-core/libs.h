

#ifndef libs_h
#define libs_h

// Imported Libraries
// #include <ADS1115_WE.h>  // i2c ADC
#include <Adafruit_BME280.h> // BME280 sensor library
#include <ArduinoJson.h>     // installed version 6.21.5 [Arduino Library Manager]
#include <WiFi.h>            // only here to turn off periferals
#include <driver/pulse_cnt.h>
#include <ledObject.h>

// Included Headers (Called from within any JSON-state-machine header or class)

#include "jsonMessenger.h" // jsonMessenger also relies on variables desifined in jsonConfig
#include "jsonStateMachine.h"

// Other Headers
// self contained
#include "adc.h"
#include "dP_sensor.h" // self contained
#include "esc.h"       // Self contained (dependency servoESP32)
#include "esp32_PinDef.h"
#include "jsonError.h"     // Self Contained
#include "persistantLog.h" // Self contained
#include "secretObject.h"  // Self contained
#include "servoESP32.h"    // self contained

#include "ledCtrl.h" // self contained

//
#include "datastore.h"    // Dependent
#include "generator.h"    // dependent on |datastore?|
#include "jsonReporter.h" // Dependent

#include "tasks.h"     // Dependent
#include "utilities.h" // utilities may be shared

#endif