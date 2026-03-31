
#include "globals.h"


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


// only used during testing!
/*
void i2c_scanner() {
  Serial.println("beggining wire");
  digitalWrite(I2C_RESET_PIN, LOW);
  delay(300);
  digitalWrite(I2C_RESET_PIN, HIGH);
  delay(300);
  Wire.begin();
  Wire.setClock(100000);  // 100kHz
  Serial.println("wire begun");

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
      Serial.print(F("No Device Found at address 0x"));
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
*/