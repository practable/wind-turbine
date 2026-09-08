

#include <Arduino.h>

// Imported Libraries
#include <ledObject.h>
// Included Libraries



// JSON-state-machine headers & libraries (Must be included in this order)
#include "stateConfig.h"  // must always be first as jsonConfig uses variables within
//#include "jsonConfig.h"
#include "jsonMessenger.h"  // jsonMessenger also relies on variables desifined in jsonConfig
#include "cmds.h"           // must be after jsonConfig.h but before states.h


// Program Attributes
#define EXPERIMENT_NAME "freeRTOS Test"
#define FIRMWARE_VERSION "0.0.0"
#define DEVELOPER "Imogen-Wren"


// Hardware Definitions
// Interrupt Pins
// On ESP32 all input pins can be used as interrupts
// ESP32 Pins & IOs
//      name   num  // [x] used?  Description
#define GPIO36 36  // [x]        Input only (VP)
#define GPIO39 39  // []         Input only (VN)
#define GPIO34 34  // [x]         Input only
#define GPIO35 35  // [x]         Input only
#define GPIO32 32  // [x]         ADC, RTC       PWM GOOD
#define GPIO33 33  // [x]         ADC, RTC       PWM GOOD
#define GPIO25 25  // []-         DAC1, ADC     GOOD FOR PWM
#define GPIO26 26  // []-         DAC2, ADC     GOOD FOR PWM
#define GPIO27 27  // [x]         ADC            GOOD FOR PWM
#define GPIO14 14  // [x]         ADC, HSPI CLK
#define GPIO12 12  // [x]         ADC, HSPI MISO (boot strapping pin)   AVOID -> flash voltage selection
#define GPIO13 13  // [x]         ADC, HSPI MOSI
#define GPIO15 15  // [x]         ADC, HSPI CS (boot strapping pin)      AVOID -> bootstrapping
#define GPIO2 2    // [x]         ADC, boot strapping pin, onboard LED   AVOID -> bootstrapping
#define GPIO4 4    // [x]         ADC                                    AVOID ??
#define GPIO16 16  // []         UART2 RX
#define GPIO17 17  // [x]         UART2 TX
#define GPIO5 5    // [x]         VSPI CS                                AVOID 6-11 -> internal flash  AVOID USING PWM/SERVO
#define GPIO18 18  // []         VSPI CLK                                   AVOID USING PWM/SERVO
#define GPIO19 19  // [x]         VSPI MISO                                      AVOID USING PWM/SERVO
#define GPIO21 21  // [x]         I2C SDA
#define GPIO22 22  // [x]         I2C SCL
#define GPIO23 23  // [x]         VSPI MOSI                                   AVOID USING PWM/SERVO

#define GPIO1 1  // UART0 TX (programming / serial)
#define GPIO3 3  // UART0 RX (programming / serial)

#define GPIO0 0  // Boot button, strapping pin

#define SDA 21  // 27
#define SCL 22  //26

#define SDA_DEPREC 27  // 21  // pin conflicts with GPIO 19, so not used for i2c, but set as INPUT for high impedence so MAIN and SPARE i2c can be shorted together to allow use of i2c header terminal blocks
#define SCL_DEPREC 26  //22

// input pin / interrupt
const int COMPARATOR_INTERRUPT_PIN = GPIO36;
// output pins
const int LOAD_ENABLE_PIN = GPIO4;
const int YAW_PIN = GPIO2;     // strapping pin but this use should be fine
const int PITCH_PIN = GPIO15;  // strapping pin but should be fine
const int CAP_ENABLE_PIN = GPIO14;
const int ESC_ENABLE_PIN = GPIO13;
const int ESC_SPEED_PPM_PIN = GPIO25;  // GPIO25;// GPIO19; // WORKS GPIO25;  //GPIO19;
const int INPUT_ONLY_MASK_PIN = GPIO19;
//const int I2C_RESET_PIN = GPIO23; depreciated
//const int I2C_MUX_PWR_PIN = GPIO32;

const int OUTPUT_PINS[] = { LOAD_ENABLE_PIN, CAP_ENABLE_PIN, ESC_ENABLE_PIN};   // all these pins are used for servo YAW_PIN, PITCH_PIN, ESC_SPEED_PPM_PIN };  // array to allow looping through o/p pins


// LED / Indicators
//#define LED_BUILTIN 13
const int BLUE_LED_PIN = GPIO33;    // Used as visible UI element, flashes when CMD received
const int GREEN_LED_PIN = GPIO17;   // Power generation level indicator
const int YELLOW_LED_PIN = GPIO12;  // Power generation level indicator
const int RED_LED_PIN = GPIO5;      // CHANGED DUE TO i2C ERROR GPIO5;   GPIO16;   // Power generation level indicator
// LED pins will all be treated as ledObject::LEDS


// Object Declaration (+ associated global vars)
// Indicator LEDs
ledObject LEDS[4] = { ledObject(BLUE_LED_PIN), ledObject(GREEN_LED_PIN), ledObject(YELLOW_LED_PIN), ledObject(RED_LED_PIN) };

// Typedef for accessing LEDS[x] in a more user friendly way LEDS[LED_BLUE].turnOn(); etc
typedef enum {
  LED_BLUE,
  LED_GREEN,
  LED_YELLOW,
  LED_RED
} ledDef_t;


jsonMessenger jsonRX;  // create a jsonMessenger object to handle commands received over Serial connection
extern stateDef_t smState; // = STATE_INIT;
extern stateDef_t lastState;

#define MAX_LINE_LENGTH (64)  // DEPRECIATED, delete once everything working

// Define Queue handle
QueueHandle_t QueueHandle;
const int QueueElementSize = 10;

typedef struct {                  // depreciated delete once everything working
  char line[MAX_LINE_LENGTH];
  uint8_t line_length;
} message_t;


uint32_t esc_active_time_mS;

// freeRTOS Files
#include "tasks.cpp"


#include "states.cpp"
#include "stateMachine.h"