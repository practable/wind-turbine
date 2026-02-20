
#include "globals.h"

void setupMux() {
  Wire.setClock(100000);             // 100kHz  / 100000  // 400000
  digitalWrite(I2C_RESET_PIN, LOW);  // reset mux IC
  delay(300);
  digitalWrite(I2C_RESET_PIN, HIGH);
  delay(300);
  Wire.begin();

  if (i2cMux.begin(0x70, Wire) == false) {
    Serial.println(F("Mux not detected"));
    while (1) {
      Serial.println(F("Please Reset Arduino"));
      delay(2000);
    }
  }
  Serial.println("Mux detected");
  delay(50);
}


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