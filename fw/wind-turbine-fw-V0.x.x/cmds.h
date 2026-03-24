#include "avr/pgmspace.h"
/*
{	"na"      : 	"n/a"		   }	,   {	"desc"	: 	"n/a"									                }

{	"stream"  : 	"null"		 }	,	  { "desc"	: 	"Start Data Streaming"					      }
{	"endst"   : 	"null"		 }	,	  { "desc"	: 	"End Data Streaming"				        	}
{	"secret"  : 	"char[8]"	 }	,	  { "desc"	:	  "set the secret word"				        	}
{	"getcal"  : 	"null"		 }	,   { "desc"	:	  "get calibration from memory"		    	}
{ "recall"  :   "null"     }	,   { "desc"	:	  "get settings data from memory"		   	}
{	"info"    : 	"null"		 }	,	  { "desc"	:	  "print settings, cal data & validity "}
{	"help"    : 	"null"		 }	,	  { "desc"	:	  "print commands list"									}

// Auth CMDs
{	"cal"     : "integer" 	,	"auth"	:	"char[8]"	 } , { "desc" : "save load cell cal to mem"	  }
{	"setmat"  : "char[16]"	,	"auth"	:	"char[8]"	 } , {	"desc" : "set material"						      }
{	"setdia"  : "char[8]"	  ,	"auth"	:	"char[8]"	 } , {	"desc" : "set diameter"						      }
{	"setang"  : "uint"		  ,	"auth"	:	"char[8]"	 } , {	"desc" : "set angle max"					      }
{	"setload" : "int"		    ,	"auth"	:	"char[8]"  } , {	"desc" : "set load max"						      }


*/

// CMND Descriptions -> Write a short description for each CMD

const char null_desc[] PROGMEM = "n/a";
// Unique Cmnds
const char desc_0[] PROGMEM = "Set Fan Speed: 0 - 180";
const char desc_1[] PROGMEM = "Set Yaw Angle: 0 - 180 deg";
const char desc_2[] PROGMEM = "Set Blade Pitch Angle: 0 - 180 deg";
const char desc_3[] PROGMEM = "Stop Fan (estop)";
const char desc_4[] PROGMEM = "Bump Fan Speed to Bump Speed";
const char desc_5[] PROGMEM = "Set load: True / False NIY";
const char desc_6[] PROGMEM = "Set Smoothing Caps: True / False NIY";
// new cmnds
const char desc_7[] PROGMEM = "Set/Reset Motor Runtime (H): UINT & AUTH";
const char desc_8[] PROGMEM = "Set/Reset Generator Rotations: UINT & AUTH";
const char desc_9[] PROGMEM = "Set/Reset Yaws Commanded: UINT & AUTH";
const char desc_10[] PROGMEM = "Set/Reset Pitch Commanded: UINT & AUTH";

// Common Commands
const char desc_A[] PROGMEM = "Set Samplerate in Hz (dflt: 1) DNU";
const char desc_B[] PROGMEM = "Set Print Rate in Hz (dflt: 1) DNU";
const char desc_C[] PROGMEM = "Start Data Streaming";
const char desc_D[] PROGMEM = "End Data Streaming";
const char desc_E[] PROGMEM = "set the secret word";
const char desc_F[] PROGMEM = "Reset to Default Condition NIY";
const char desc_G[] PROGMEM = "print sensor data & status NIY";
const char desc_H[] PROGMEM = "print commands list";










const char *const cmdDesc[] PROGMEM = {
  null_desc,
  desc_0, desc_1, desc_2, desc_3, desc_4, desc_5, desc_6, desc_7, desc_8, desc_9, desc_10,
  desc_A, desc_B, desc_C, desc_D, desc_E, desc_F, desc_G,
  desc_H
};


void print_cmds() {
 // Serial.println(F("{\"na     \" : \"n/a\", \"desc\" : \"n/a\"}"));
  // Unique Commands Here

  // ---
  // Serial.println(F("{\"sample \" : \"1 to 200 \", \"desc\" : \"Set Samplerate in Hz (dflt: 1)\"}"));
  // Serial.println(F("{\"print  \" : \"1 to 200 \", \"desc\" : \"Set Print Rate in Hz (dflt: 1) \"}"));
  // Serial.println(F("{\"stream \" : \"null\", \"desc\" : \"Start Data Streaming  \"}"));
  // Serial.println(F("{\"endst  \" : \"null \", \"desc\" : \"End Data Streaming  \"}"));
  // Serial.println(F("{\"secret \" : \"char[8]\", \"desc\" : \"set the secret word  \"}"));
  // Serial.println(F("{\"info\"    : \"null\", \"desc\" : \"print sensor data & status \"}"));
  // Serial.println(F("{\"help\"    : \"null\", \"desc\" : \"print commands list\"}"));
}

// prints a single command from lists
void print_cmd2(uint8_t cmnd_num) {
  StaticJsonDocument<120> jsonCMDs;
  char cmdBuffer[10];
  char typeBuffer[10];
  sprintf(cmdBuffer, "%-7s", jsonStateMap[cmnd_num].cmd);
  sprintf(typeBuffer, "%-8s", typeNames[jsonStateMap[cmnd_num].data_type]);
  char buffer[60];
  strcpy_P(buffer, (char *)pgm_read_ptr(&(cmdDesc[cmnd_num])));  // Necessary casts and dereferencing, just copy.
  jsonCMDs[cmdBuffer].set(typeBuffer);
  jsonCMDs[F("desc")].set(buffer);
  serializeJson(jsonCMDs, Serial);
  Serial.println();
}

void print_cmds2() {
  for (int i = 0; i < NUM_CMDS; i++) {
    print_cmd2(i);
  }
}
