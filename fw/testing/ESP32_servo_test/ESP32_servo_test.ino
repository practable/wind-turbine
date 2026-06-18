#include <iot_servo.h>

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




const int YAW_PIN = GPIO2;     // strapping pin but this use should be fine
const int PITCH_PIN = GPIO15;  // strapping pin but should be fine



servo_config_t servoConfig = {
  .max_angle = 180,
  .min_width_us = 500,
  .max_width_us = 2500,
  .freq = 50,
  .timer_number = LEDC_TIMER_0,
  .channels = {
    .servo_pin = {
      PITCH_PIN },
    .ch = { LEDC_CHANNEL_0 },
  },
  .channel_number = 1,
};




void attach() {
  iot_servo_init(LEDC_LOW_SPEED_MODE, &servoConfig);
}


void write(float angle) {
  iot_servo_write_angle(LEDC_LOW_SPEED_MODE, 0, angle);
}



void setup() {
  attach()
}

void loop() {
  write(0);
  delay(3000);
  write(180);
  delay(3000);
}
