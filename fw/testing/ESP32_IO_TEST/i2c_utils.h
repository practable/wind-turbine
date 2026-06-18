
#include "globals.h"


// New code using external i2c controller

/*
void i2c_setup() {
  Wire.begin();
}

bool ping_i2c(uint8_t addr) {
  Wire.beginTransmission(addr);
  byte error = Wire.endTransmission();
  if (error == 0) {
    json_error_data("info", "device found", "addr", addr);
    return true;
  } else if (error == 4){
    json_error_data("error", "Unknown Error", "addr", addr);
    return false;
  } else {
    json_error_data("error", "Device Not Found", "addr", addr);
    return false;
  }
  return false;
}


sensorData_t get_i2c_data() {
  sensorData_t data;
  Wire.requestFrom((uint8_t)I2C_SERVICE_ADDR, sizeof(packet));

  if (Wire.available() == sizeof(packet)) {
    i2c_attempts = 0;
    Wire.readBytes((char*)&packet, sizeof(packet));
    if (packet.header == PACKET_HEADER) {
      data = packet.data;
      return data;
    } else {
      json_error("warning", "Bad i2c header");
    }
  }   else {
      i2c_attempts++;
      json_error_data("warning", "Wire Unavailable", "attempts", i2c_attempts);
    }
     //ram.getPrintStats("returnSenseData");
    return sensorData;  // return the global with data unchanged
  }

*/


/*  --Old Things related to Mux--

uint8_t request_bytes() {
  uint8_t bytes_rx;
  bytes_rx = (Wire.requestFrom(uint8_t(0x28), sizeof(bytes_rx)));
  Serial.println(bytes_rx);
  return bytes_rx;
}


void recover_i2c_bus() {
  pinMode(SDA, INPUT_PULLUP);
  pinMode(SCL, OUTPUT);
  for (int i = 0; i < 9; i++) {
    digitalWrite(SCL, HIGH);
    delayMicroseconds(5);
    digitalWrite(SCL, LOW);
    delayMicroseconds(5);
  }
  // send stop condition
  pinMode(SDA, OUTPUT);
  digitalWrite(SDA, LOW);
  delayMicroseconds(5);
  digitalWrite(SCL, HIGH);
  delayMicroseconds(5);
  digitalWrite(SDA, HIGH);
  delayMicroseconds(5);
  pinMode(SDA, INPUT_PULLUP);
}

void reset_mux() {
  digitalWrite(I2C_RESET_PIN, LOW);  // reset mux IC
  delay(10);
  digitalWrite(I2C_RESET_PIN, HIGH);
  delay(10);
}


void power_mux() {
  digitalWrite(I2C_MUX_PWR_PIN, HIGH);
}

void power_off_mux() {
  digitalWrite(I2C_MUX_PWR_PIN, LOW);
}

void power_cycle_mux() {
  digitalWrite(I2C_MUX_PWR_PIN, LOW);  // reset mux IC
  delay(1000);
  digitalWrite(I2C_MUX_PWR_PIN, HIGH);
  delay(100);
}


void setupMux() {
  //
  // delay(100);
  // reset_mux();
  delay(500);
  Wire.begin();
  Wire.setClock(100000);  // 100kHz  / 100000  // 400000
                          //Wire.setTimeout(25, true);
  while (i2cMux.begin(0x70, Wire) == false) {
    json_error("ERROR", "Mux not detected");
  }
  json_error("info", "Mux detected");
  delay(50);
}

*/


// only used during testing!

void i2c_scanner() {
 // Serial.println("beggining wire");
 // digitalWrite(I2C_RESET_PIN, LOW);
//  delay(300);
 // digitalWrite(I2C_RESET_PIN, HIGH);
 // delay(300);
 // Wire.begin();
//  Wire.setClock(100000);  // 100kHz
 // Serial.println("wire begun");

  byte nDevices = 0;
  for (byte address = 0; address < 127; address++) {
    // Serial.println("starting TX");
    Wire.beginTransmission(address);
    // Serial.println("ending_tx");
    byte error = Wire.endTransmission();
    Serial.print("got byte: ");
    Serial.println(error);

    if (error == 0) {
      Serial.print(F("I2C device found at address 0x"));
      if (address < 0x10) {
        Serial.print("0");
      }
      Serial.print(address, HEX);
      Serial.println();

      nDevices++;
    } else if (error == 4) {
      Serial.print(F("Unknown error at address 0x"));
      if (address < 0x10) {
        Serial.print("0");
      }
      Serial.println(address, HEX);
    } else {
     // Serial.print(F("No Device Found at address 0x"));
      if (address < 0x10) {
        Serial.print("0");
      }
      Serial.print(address, HEX);
      Serial.println();
    }
  }

  if (nDevices == 0) {
    Serial.println(F("No I2C devices found"));
  } else {
    Serial.println(F("Done"));
  }

  delay(100);
}
