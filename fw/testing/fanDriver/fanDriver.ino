/*
Test firmware for brushless DC motor + ESC as wind driving system for the wind turbine remote lab. Simple speed control of motor using a potentiometer.

david.reid@ed.ac.uk
25/08/2025

Derived from dronesaw-prototype firmware by Imogen Heard
https://github.com/practable/drone-seesaw/tree/fw-dev/fw/dronesaw-prototype
and 
https://github.com/Olivabot/arduino-brushless-potentiometer-control
*/

#include <Servo.h>

// ESC
#define ESC_PIN 9
Servo esc;
#define ESC_MAX_PULSE_WIDTH 2000
#define ESC_MIN_PULSE_WIDTH 1000
#define ESC_UPPER_LIMIT 180
#define ESC_LOWER_LIMIT 0
#define ESC_ZERO_uS 800
#define ESC_OPEN_uS 2200
int escSignal;

//potentiometer
#define POT_PIN A0
int potValue;

//timing
unsigned long previousTime = 0;
const unsigned long timeInterval = 100; //millis

void setup() {
  pinMode(ESC_PIN, OUTPUT);
  pinMode(POT_PIN, INPUT);
  esc.attach(ESC_PIN, ESC_MIN_PULSE_WIDTH, ESC_MAX_PULSE_WIDTH);
  esc.write(0);
  delay(1000);

  Serial.begin(115200);
  while(!Serial);

}

void loop() {
  potValue = analogRead(POT_PIN);
  escSignal = map(potValue, 0, 1023, ESC_LOWER_LIMIT, ESC_UPPER_LIMIT);
  esc.write(escSignal);

  if(millis() - previousTime >= timeInterval){
    report();
    previousTime = millis();
  }

}

void report(){
  Serial.print("{\"t\":");
  Serial.print(millis());
  Serial.print(",\"pot\":");
  Serial.print(potValue);
  Serial.print(",\"esc\":");
  Serial.print(escSignal);
  Serial.println("}");
}
