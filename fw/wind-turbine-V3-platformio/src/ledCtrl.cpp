
#include "ledCtrl.h"

void ledCtrl::leds_init() {
    for (int i = 0; i < 4; i++) {
        ledCtrl::LEDS[i].begin();
        ledCtrl::LEDS[i].turnOn();
        delay(200);
        LEDS[i].turnOff();
        delay(50);
    }
    delay(500);

    //   for (int i = 0; i < 4; i++) {
    //       LEDS[i].turnOff();
    //       delay(50);
    //  }
}

void ledCtrl::led_handler(int ledNum, bool ledState) {
    if (ledState) {
        LEDS[ledNum].turnOn();
    } else {
        LEDS[ledNum].turnOff();
    }
}

void ledCtrl::voltage_to_led_display(float voltage) {
    uint8_t ledState = 0b0;
    if (voltage < LOW_LEVEL_INDICATOR) {
        ledState = 0b00000000;
    } else {
        if (voltage >= LOW_LEVEL_INDICATOR) {
            ledState = ledState | 0b00000001;
        }
        if (voltage >= MID_LEVEL_INDICATOR) {
            ledState = ledState | 0b00000010;
        }
        if (voltage >= HIGH_LEVEL_INDICATOR) {
            ledState = ledState | 0b00000100;
        }
    }
    led_handler(LED_GREEN, ledState & 0b00000001);
    led_handler(LED_YELLOW, ledState & 0b00000010);
    led_handler(LED_RED, ledState & 0b00000100);
}

void ledCtrl::flash_led(int ledNum) {
    for (int i = 0; i < 3; i++) {
        LEDS[ledNum].turnOn();
        delay(100);
        LEDS[ledNum].turnOff();
        delay(100);
    }
}