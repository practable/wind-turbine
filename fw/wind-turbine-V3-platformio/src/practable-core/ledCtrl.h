/*   Control of the onboard LEDs



*/

#ifndef ledCtrl_h
#define ledCtrl_h

#if (ARDUINO >= 100)
#include <Arduino.h>
#else
#include <wProgram.h>
#endif

#include "ledObject.h"
#include "practable-core/limits.h"

// Typedef for accessing LEDS[x] in a more user friendly way LEDS[LED_BLUE].turnOn(); etc
typedef enum { LED_BLUE, LED_GREEN, LED_YELLOW, LED_RED } ledDef_t;

class ledCtrl {
  public:
    ledObject LEDS[4];

    // constructor
    ledCtrl(int bluePin, int greenPin, int yellowPin, int redPin) : LEDS{ledObject(bluePin), ledObject(greenPin), ledObject(yellowPin), ledObject(redPin)} {}

    void leds_init();

    void led_handler(int ledNum, bool ledState);

    void voltage_to_led_display(float voltage);

    void flash_led(int ledNum = 0);

  private:
    uint8_t ledState = 0b00000000; // 3 bits for 3 LEDs, 0 = off, 1 = on
};

#endif