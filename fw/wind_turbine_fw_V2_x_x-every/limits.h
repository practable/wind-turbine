/*   limits.h

- Documents & Defines all physical hardware limitations



*/

// allowed values are not inclusive
#define PITCH_MIN 26
#define PITCH_MAX 69

#define YAW_MIN 0
#define YAW_MAX 131

#define FAN_SPEED_MAX 101
#define FAN_BUMP_SPEED 101

#define TURBINE_SPEED_WARNING_HZ 33.0
#define TURBINE_SPEED_MAX_HZ 38

#define GENERATOR_V_WARNING 2.1
#define GENERATOR_V_MAX 2.3

#define TURBINE_ACC_WARNING_dHZ_S  4
#define TURBINE_ACC_MAX_dHZ_S  6


#define MOTOR_UPDATE_DELAY_mS  50 //10 50

