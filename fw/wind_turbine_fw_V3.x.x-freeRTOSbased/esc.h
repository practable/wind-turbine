#pragma once

//#include "globals.h"



#ifndef esc_h
#define esc_h

#if (ARDUINO >= 100)
#include <Arduino.h>
#else
#include <wProgram.h>
#endif

void throttle_reset();
void disable_esc();
void enable_esc() ;
float estimate_rpm();
void setup_ESC();
void ESC_loop();


#endif