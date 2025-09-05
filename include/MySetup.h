
// ==============================================
// Pin definitions for the encoders (orientation-based)
// Use sequential placeholder pins for demo; replace with real pins later
// ==============================================
#define ENC_FL_A 1 // Placeholder pin for Encoder Front-Left A
#define ENC_FL_B 2 // Placeholder pin for Encoder Front-Left B
#define ENC_FR_A 3 // Placeholder pin for Encoder Front-Right A
#define ENC_FR_B 4 // Placeholder pin for Encoder Front-Right B
#define ENC_BL_A 5 // Placeholder pin for Encoder Back-Left A
#define ENC_BL_B 6 // Placeholder pin for Encoder Back-Left B
#define ENC_BR_A 7 // Placeholder pin for Encoder Back-Right A
#define ENC_BR_B 8 // Placeholder pin for Encoder Back-Right B

// ==============================================
// Pin definitions for the motors (IBT-2 inputs; orientation-based)
// Use sequential placeholder pins for demo; replace with real pins later
// ==============================================
#define MOTOR_FL_A 9  // Placeholder pin for Motor Front-Left A
#define MOTOR_FL_B 10 // Placeholder pin for Motor Front-Left B
#define MOTOR_FR_A 11 // Placeholder pin for Motor Front-Right A
#define MOTOR_FR_B 12 // Placeholder pin for Motor Front-Right B
#define MOTOR_BL_A 13 // Placeholder pin for Motor Back-Left A
#define MOTOR_BL_B 14 // Placeholder pin for Motor Back-Left B
#define MOTOR_BR_A 15 // Placeholder pin for Motor Back-Right A
#define MOTOR_BR_B 16 // Placeholder pin for Motor Back-Right B

// ==============================================
// PWM Channel definitions for the motors (orientation-based)
// Use sequential placeholder channel numbers for demo
// ==============================================
#define PWM_FL_A 1 // PWM Channel attached to MOTOR_FL_A
#define PWM_FL_B 2 // PWM Channel attached to MOTOR_FL_B
#define PWM_FR_A 3 // PWM Channel attached to MOTOR_FR_A
#define PWM_FR_B 4 // PWM Channel attached to MOTOR_FR_B
#define PWM_BL_A 5 // PWM Channel attached to MOTOR_BL_A
#define PWM_BL_B 6 // PWM Channel attached to MOTOR_BL_B
#define PWM_BR_A 7 // PWM Channel attached to MOTOR_BR_A
#define PWM_BR_B 8 // PWM Channel attached to MOTOR_BR_B

// ==============================================
// Variables
// ==============================================
unsigned long Serial_time = 0;           // Serial time in us
double w1 = 0, w1_ref = 0, MOT1_cmd = 0; // Motor 1 speed, reference, command
double w2 = 0, w2_ref = 0, MOT2_cmd = 0; // Motor 2 speed, reference, command
double w3 = 0, w3_ref = 0, MOT3_cmd = 0; // Motor 3 speed, reference, command
double w4 = 0, w4_ref = 0, MOT4_cmd = 0; // Motor 4 speed, reference, command
volatile long EncoderTick1 = 0;          // Encoder tick count for encoder 1
volatile long EncoderTick2 = 0;          // Encoder tick count for encoder 2
volatile long EncoderTick3 = 0;          // Encoder tick count for encoder 3
volatile long EncoderTick4 = 0;          // Encoder tick count for encoder 4
