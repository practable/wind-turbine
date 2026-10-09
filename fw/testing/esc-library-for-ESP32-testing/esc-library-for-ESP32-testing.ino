#include "esc.h"

#define ESC_SPEED_PPM_PIN 25  // GPIO25
#define ESC_ENABLE_PIN 13


ESC esc(ESC_SPEED_PPM_PIN, ESC_ENABLE_PIN);

//servoESP32 servo;


void setup() {
  Serial.begin(115200);
  delay(1200);
  Serial.println("\n\nESC Class for servoESP32 Test Firmware");
  delay(500);
  esc.setup_ESC();
  esc.set_throttle(0);
  delay(2000);
  //esc.enable_esc();
  while (1)
    ;
  // esc.set_throttle_target(180);
  esc.set_throttle_target(90);
  // servo.attach(ESC_SPEED_PPM_PIN);
  // servo.set_target(30);
}

uint32_t last_printtime_mS = 0;

void loop() {
  esc.ESC_loop();
  if (millis() - last_printtime_mS >= 500) {
    Serial.printf("Target: %i, Current: %i, Status: %s\n", esc.get_throttle_target(), esc.get_current_throttle(), esc.esc_stateNames[esc.escStatus]);
    last_printtime_mS = millis();
  }
}