#include <Wire.h>


#define PACKET_HEADER 0xAA
#define I2C_SERVICE_ADDR 0x55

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

packet_t packet;

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("wt-i2c-controller-TEST");
  Wire.begin();
}

uint16_t attempts = 0;

void loop() {
  Wire.requestFrom(uint8_t(I2C_SERVICE_ADDR), sizeof(packet));

  if (Wire.available() == sizeof(packet)) {
    attempts = 0;
    Wire.readBytes((char*)&packet, sizeof(packet));

    if (packet.header == PACKET_HEADER) {
      Serial.print("Time: ");
      Serial.println(packet.data.timestamp);
      Serial.print("Temp: ");
      Serial.println(packet.data.temperature);
      Serial.print("Pressure: ");
      Serial.println(packet.data.pressure);
      Serial.print("Humidity: ");
      Serial.println(packet.data.humidity);
      Serial.print("Altitude: ");
      Serial.println(packet.data.altitude);
      Serial.println();
    } else {
      Serial.println("Bad header");
    }
  } else {
    attempts++;
    Serial.print("Wire Unavailable, Attempts: ");
    Serial.println(attempts);
  }

  delay(1000);
}
