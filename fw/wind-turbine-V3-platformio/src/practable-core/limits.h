/*   limits.h

- Documents & Defines all physical hardware limitations



*/

// allowed values are not inclusive
#define PITCH_MIN 0
#define PITCH_MAX 62

#define YAW_MIN 0
#define YAW_MAX 120

#define FAN_SPEED_MAX 70
#define FAN_BUMP_SPEED 80

#define FAN_TIMEOUT_S 300  // 5 mins
#define ESC_TIMEOUT_S 7200 // 2 hours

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
