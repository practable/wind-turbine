/*  Wind Turbine i2c Sensor Expansion Board


// Offload some of the heavy lifting i2c tasks to an additional microcontroller for future flexibility


Imogen Heard 
03/04/2026


*/

#include <ledObject.h>
#include <autoDelay.h>
//#include <arduinoJson.h>

#include <SoftwareWire.h>
#include <SPI.h>
//#include <Wire.h>

#include <Adafruit_BME280.h>


#define RED_LED_PIN 12
#define YELLOW_LED_PIN 7
#define GREEN_LED_PIN 8

#define I2C_SERVICE_ADDR 0x08

#define SEALEVELPRESSURE_HPA (1013.25)



autoDelay sampleDelay;

ledObject leds[3] = { ledObject(GREEN_LED_PIN), ledObject(YELLOW_LED_PIN), ledObject(RED_LED_PIN) };

SoftwareWire sWire(A4, A5);  // for BME


// Environment Sensing
Adafruit_BME280 bme;  // use I2C interface
Adafruit_Sensor *bme_temp = bme.getTemperatureSensor();
Adafruit_Sensor *bme_pressure = bme.getPressureSensor();
Adafruit_Sensor *bme_humidity = bme.getHumiditySensor();

// Typedef for accessing LEDS[x] in a more user friendly way LEDS[LED_BLUE].turnOn(); etc
typedef enum {
  LED_GREEN,
  LED_YELLOW,
  LED_RED
} ledDef_t;


// Emulated i2c (5v bus)
void setup_i2c_service() {
}

// Hardware i2c 5v -> 3v3 bus
void setup_i2c_controller() {
  uint16_t status;
  // status = bme.begin(&sWire);
  status = bme.begin(0x76, sWire);
  if (!status) {
    Serial.println("Could not find a valid BME280 sensor, check wiring, address, sensor ID!");
    Serial.print("SensorID was: 0x");
    Serial.println(bme.sensorID(), 16);
    Serial.print("        ID of 0xFF probably means a bad address, a BMP 180 or BMP 085\n");
    Serial.print("   ID of 0x56-0x58 represents a BMP 280,\n");
    Serial.print("        ID of 0x60 represents a BME 280.\n");
    Serial.print("        ID of 0x61 represents a BME 680.\n");
    while (1) delay(10);
  }
}

void printValues() {
  Serial.print("Temperature = ");
  Serial.print(bme.readTemperature());
  Serial.println(" °C");

  Serial.print("Pressure = ");

  Serial.print(bme.readPressure() / 100.0F);
  Serial.println(" hPa");

  Serial.print("Approx. Altitude = ");
  Serial.print(bme.readAltitude(SEALEVELPRESSURE_HPA));
  Serial.println(" m");

  Serial.print("Humidity = ");
  Serial.print(bme.readHumidity());
  Serial.println(" %");

  Serial.println();
}


void setup() {
  Serial.begin(115200);
  Serial.println("Wind Tunnel i2C Expansion Board!");
  for (int i = 0; i < 3; i++) {
    leds[i].begin(true);
    delay(500);
  }
  delay(1000);
  for (int i = 0; i < 3; i++) {
    leds[i].turnOff();
  }
  leds[LED_YELLOW].turnOn();
  Serial.println("Setting up i2c!");
  setup_i2c_controller();
  leds[LED_YELLOW].turnOff();
  leds[LED_GREEN].turnOn();
}



void loop() {
  printValues();
  delay(1000);
}
