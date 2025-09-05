#include <Arduino.h> // Arduino library for basic functions

// The follwing libraries are custom libraries.
// Header files (.h) contains function declarations, and are located in the include folder
// Sources (.cpp) contains function definitions, and are located in the src folder
#include "MySetup.h"      // Pin and variable definitions
#include "MyEncoder.h"    // Library for the encoder
#include "MyMotor.h"      // Library for the motor
#include "MyController.h" // Library for the controller
#include "MySerial.h"     // Library for the controller

Encoder encoder1(ENC_FL_A, ENC_FL_B);                     // Encoder Front-Left
Encoder encoder2(ENC_FR_A, ENC_FR_B);                     // Encoder Front-Right
Encoder encoder3(ENC_BL_A, ENC_BL_B);                     // Encoder Back-Left
Encoder encoder4(ENC_BR_A, ENC_BR_B);                     // Encoder Back-Right
Motor motor1(MOTOR_FL_A, MOTOR_FL_B, PWM_FL_A, PWM_FL_B); // Motor Front-Left
Motor motor2(MOTOR_FR_A, MOTOR_FR_B, PWM_FR_A, PWM_FR_B); // Motor Front-Right
Motor motor3(MOTOR_BL_A, MOTOR_BL_B, PWM_BL_A, PWM_BL_B); // Motor Back-Left
Motor motor4(MOTOR_BR_A, MOTOR_BR_B, PWM_BR_A, PWM_BR_B); // Motor Back-Right
Controller controller1(&w1, &MOT1_cmd, &w1_ref);          // Controller for motor 1
Controller controller2(&w2, &MOT2_cmd, &w2_ref);          // Controller for motor 2
Controller controller3(&w3, &MOT3_cmd, &w3_ref);          // Controller for motor 3
Controller controller4(&w4, &MOT4_cmd, &w4_ref);          // Controller for motor 4

//==============================================
// Arduino Setup
//==============================================
void setup()
{
  encoder1.begin(); // Initialize encoders
  encoder2.begin();
  encoder3.begin();
  encoder4.begin();
  motor1.begin(); // Initialize motors
  motor2.begin();
  motor3.begin();
  motor4.begin();
  controller1.begin(); // Initialize controllers
  controller2.begin();
  controller3.begin();
  controller4.begin();
  SerialBegin(); // Initialize the serial communication
}

void loop()
{
  EncoderTick1 = encoder1.getCount(); // Update encoder counts
  EncoderTick2 = encoder2.getCount();
  EncoderTick3 = encoder3.getCount();
  EncoderTick4 = encoder4.getCount();
  w1 = encoder1.getVelocity(); // Update velocities
  w2 = encoder2.getVelocity();
  w3 = encoder3.getVelocity();
  w4 = encoder4.getVelocity();
  controller1.compute(); // Compute PID outputs
  controller2.compute();
  controller3.compute();
  controller4.compute();
  motor1.send_pwm(MOT1_cmd); // Apply PWM commands
  motor2.send_pwm(MOT2_cmd);
  motor3.send_pwm(MOT3_cmd);
  motor4.send_pwm(MOT4_cmd);
  SerialDataPrint(); // Print the data to the Serial Monitor
  SerialDataWrite(); // Read serial commands
}
