/*  Wind Turbine i2c Sensor Expansion Board


// Offload some of the heavy lifting i2c tasks to an additional microcontroller for future flexibility


// modded to send dummy data if no BME280 -> remove later (make optional)

Imogen Heard 
03/04/2026


*/

/* External Debugging Indicators

| red   | Yellow  | Green | Status                                |
|---    |---      |---    |---                                    |
|   0   |   0     |   0   | No Power                              |
|   1   |   1     |   1   | Bootup                                |
|   0   |   1     |   0   | i2C sensor not found at boot (reboot) |
|   1   |   x     |   x   | No Requests                           |
|   0   |   flash |   1   | Running correctly                     |
|   x   |   x     |   0   | I2c sensor returning NAN (check connection & reboot)| 


*/

#include <ledObject.h>
#include <autoDelay.h>
//#include <arduinoJson.h>


#include <Wire.h>
#include <Adafruit_BME280.h>


#define RED_LED_PIN 4
#define YELLOW_LED_PIN 2
#define GREEN_LED_PIN 15


// 3v3 sensor bus
#define SDA_1 27
#define SCL_1 26

// 5v MCU <--> MCU bus
//#define SDA_0 21   // these are the default pins, needed for slave mode
//#define SCL_0 22
#define I2C_SERVICE_ADDR 0x55


#define SEALEVELPRESSURE_HPA (1013.25)

const uint32_t warning_timeout_mS = 5000;
uint32_t last_request_mS = 0;



autoDelay sampleDelay;

ledObject leds[3] = { ledObject(GREEN_LED_PIN), ledObject(YELLOW_LED_PIN), ledObject(RED_LED_PIN) };

//TwoWire i2c_mcu = TwoWire(0);
TwoWire i2c_sense = TwoWire(1);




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

// struct to pass over i2c -> expand for more datapoints

#define PACKET_HEADER 0xAA

struct __attribute__((packed)) sensorData_t {
  uint32_t timestamp;
  float temperature;
  float pressure;
  float humidity;
  float altitude;
};

struct __attribute__((packed)) packet_t {
  uint8_t header;
  sensorData_t data;
};

sensorData_t sensorData;

packet_t packet;

bool requestHandled = false;


uint32_t i = 0;

bool bme_found = false;

// Emulated i2c (5v bus)
void setup_i2c_service() {
  // i2c_mcu.begin(SDA_1, SCL_1, (uint8_t)I2C_SERVICE_ADDR);
  // i2c_mcu.onRequest(requestEvent);
  Wire.begin(I2C_SERVICE_ADDR);
  Wire.onRequest(requestEvent);
}


void setup_i2c_controller() {
  i2c_sense.begin(SDA_1, SCL_1, 100000);
  uint16_t status;
  status = bme.begin(0x76, &i2c_sense);
  if (!status) {
    Serial.println("Could not find a valid BME280 sensor, check wiring, address, sensor ID!");
    Serial.print("SensorID was: 0x");
    Serial.println(bme.sensorID(), 16);
    Serial.print("        ID of 0xFF probably means a bad address, a BMP 180 or BMP 085\n");
    Serial.print("   ID of 0x56-0x58 represents a BMP 280,\n");
    Serial.print("        ID of 0x60 represents a BME 280.\n");
    Serial.print("        ID of 0x61 represents a BME 680.\n");
    // while (1) delay(10);
  } else {
    bme_found = true;
    leds[LED_YELLOW].turnOff();
    leds[LED_GREEN].turnOn();
  }
}


void requestEvent() {
  packet.header = PACKET_HEADER;
  packet.data = sensorData;
  Wire.write((uint8_t *)&packet, sizeof(packet));
  requestHandled = true;
}

void requestIndicator() {
  if (requestHandled) {
    leds[LED_YELLOW].blinkEvent(1);
    leds[LED_RED].turnOff();
    Serial.println("Received Request");
    printValues(sensorData);
    last_request_mS = millis();
    requestHandled = false;
  }
}



void sample_data(sensorData_t &data) {
  data.timestamp = millis();
  data.temperature = bme.readTemperature();
  // Serial.println(bme.sensorConnected());
  data.pressure = bme.readPressure() / 100.0F;  //  /100.0F ?
  data.humidity = bme.readHumidity();
  data.altitude = bme.readAltitude(SEALEVELPRESSURE_HPA);

  if (isnan(data.temperature) || isnan(data.pressure) || isnan(data.humidity)) {
    leds[LED_GREEN].turnOff();
    // could change board to repower BME from output pin but leaving for now
  } else if (!bme.sensorConnected()) {
    leds[LED_GREEN].turnOff();
    // could change board to repower BME from output pin but leaving for now
  } else {
    leds[LED_GREEN].turnOn();
  }
}

void printValues(const sensorData_t &data) {
  Serial.print("Timestamp = ");
  Serial.println(data.timestamp);

  Serial.print("Temperature = ");
  Serial.print(data.temperature);
  Serial.println(" °C");

  Serial.print("Pressure = ");

  Serial.print(data.pressure);  // / 100.0F);
  Serial.println(" hPa");

  Serial.print("Approx. Altitude = ");
  Serial.print(data.altitude);
  Serial.println(" m");

  Serial.print("Humidity = ");
  Serial.print(data.humidity);
  Serial.println(" %");

  Serial.println();
}


void leds_loop() {
  for (int i = 0; i < 3; i++) {
    leds[i].performBlink();
  }
}


void setup() {
  Serial.begin(115200);
  delay(2000);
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
  setup_i2c_service();
  Serial.println("Waiting for request...");
}



void loop() {
  if (sampleDelay.millisDelay(1000)) {
    if (bme_found) {
      sample_data(sensorData);
    } else {
      sensorData.timestamp = millis();
      sensorData.temperature = 24.0;
      sensorData.pressure = 1015.00;
      sensorData.humidity = 30.0;
      sensorData.altitude = 987654321.0;
    }
  }
  if (millis() - last_request_mS >= warning_timeout_mS) {
    leds[LED_RED].turnOn();
  }
  requestIndicator();
  leds_loop();
}
