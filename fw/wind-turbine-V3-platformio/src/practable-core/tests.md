#tests.md 

_Run `{"help":1}` command and copy all functions into this document. Then run each function and ensure that it returned desired behaviour_

- Check against limits.h for boundaries of action

```
#define PITCH_MIN 26
#define PITCH_MAX 69

#define YAW_MIN 0
#define YAW_MAX 131

#define FAN_SPEED_MAX 101
#define FAN_BUMP_SPEED 60

#define TURBINE_SPEED_WARNING_HZ 32.0
#define TURBINE_SPEED_MAX_HZ 38.0

#define GENERATOR_V_WARNING 1.8
#define GENERATOR_V_MAX 2.08

#define TURBINE_ACC_WARNING_dHZ_S 10.0
#define TURBINE_ACC_MAX_dHZ_S 16.0

#define MOTOR_UPDATE_DELAY_mS 50 // 10 50

#define LOW_LEVEL_INDICATOR 0.6
#define MID_LEVEL_INDICATOR 1.3
#define HIGH_LEVEL_INDICATOR 1.8
```


## Help Command Response
```
[x]         {"na     ":"EMPTY   ","desc":"n/a"}
[x]         {"fan    ":"FLOAT   ","desc":"Set Fan Speed: 0 - 180"}                         // Hardware error, ESC does not power down when in disabled state, does not affect user
[x]         {"yaw    ":"FLOAT   ","desc":"Set Yaw Angle: 0 - 180 deg"}
[x]         {"pitch  ":"FLOAT   ","desc":"Set Blade Pitch Angle: 0 - 180 deg"}
[x]         {"stop   ":"EMPTY   ","desc":"Stop Fan (estop)"}
[x]         {"bump   ":"EMPTY   ","desc":"Bump Fan Speed to Bump Speed"}
[x]         {"load   ":"BOOL    ","desc":"Set load: True / False"}
[x]         {"smooth ":"BOOL    ","desc":"Set Smoothing Caps: True / False"}
[x]        {"mt_rntm":"AUTHINT ","desc":"Set/Reset Motor Runtime (S): INT & AUTH"}            // AUTHINT type will raise unhandled exception if "auth" is not passed alongside. 
[x]        {"gen_rot":"AUTHINT ","desc":"Set/Reset Generator Rotations: INT & AUTH"}          // need to edit jsonMessenger to guard against this behaviour
[x]        {"yaw_cmd":"AUTHINT ","desc":"Set/Reset Yaws Commanded: INT & AUTH"}
[x]        {"ptch_cmd":"AUTHINT ","desc":"Set/Reset Pitch Commanded: INT & AUTH"}
[x]        {"sample ":"UINT    ","desc":"Set Samplerate in Hz (dflt: 1) DNU"}      //disabled and displays message
[x]        {"print  ":"UINT    ","desc":"Set Print Rate in Hz (dflt: 1) DNU"}
[x]        {"stream ":"EMPTY   ","desc":"Start Data Streaming"}
[x]        {"endst  ":"EMPTY   ","desc":"End Data Streaming"}
[x]        {"secret ":"CSTRING ","desc":"set the secret word"}
[x]        {"reset  ":"EMPTY   ","desc":"Reset to Default Condition NIY"}           //disabled and displays message
[x]        {"info   ":"EMPTY   ","desc":"print sensor data & status NIY"}          //disabled and displays message
[x]         {"help   ":"EMPTY   ","desc":"print commands list"}

```