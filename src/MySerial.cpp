#include "MySerial.h"

extern double w1, w1_ref, MOT1_cmd; // Motor 1 variables - defined in MySetup.h
extern double w2, w2_ref, MOT2_cmd; // Motor 2 variables - defined in MySetup.h
extern double w3, w3_ref, MOT3_cmd; // Motor 3 variables - defined in MySetup.h
extern double w4, w4_ref, MOT4_cmd; // Motor 4 variables - defined in MySetup.h
extern volatile long EncoderTick1;  // Encoder tick counts - defined in MySetup.h
extern volatile long EncoderTick2;
extern volatile long EncoderTick3;
extern volatile long EncoderTick4;
extern unsigned long Serial_time; // Time for serial communication - defined in MySetup.h

void SerialBegin() // Function to initialize the serial communication
{
    Serial.begin(115200);
    while (!Serial);
}

void SerialDataPrint() // Function to print the data to the Serial Monitor
{
    if (micros() - Serial_time >= 10000)
    {
        Serial_time = micros();
        Serial.print(w1);
        Serial.print("\t");
        Serial.print(w1_ref);
        Serial.print("\t");
        Serial.print(MOT1_cmd);
        Serial.print("\t");
        Serial.print(EncoderTick1);
        Serial.print("\t");
        Serial.print(w2);
        Serial.print("\t");
        Serial.print(w2_ref);
        Serial.print("\t");
        Serial.print(MOT2_cmd);
        Serial.print("\t");
        Serial.print(EncoderTick2);
        Serial.print("\t");
        Serial.print(w3);
        Serial.print("\t");
        Serial.print(w3_ref);
        Serial.print("\t");
        Serial.print(MOT3_cmd);
        Serial.print("\t");
        Serial.print(EncoderTick3);
        Serial.print("\t");
        Serial.print(w4);
        Serial.print("\t");
        Serial.print(w4_ref);
        Serial.print("\t");
        Serial.print(MOT4_cmd);
        Serial.print("\t");
        Serial.print(EncoderTick4);
        Serial.println();
    }
}

// Function to write the data to the Serial Monitor
// Commands:
// q5 sets motor1 ref to 5 rad/s (legacy)
// q1 5 -> motor1; q2 5 -> motor2; q3 5 -> motor3; q4 5 -> motor4
void SerialDataWrite()
{
    static String received_chars;
    while (Serial.available())
    {
        char inChar = (char)Serial.read();
        received_chars += inChar;
        if (inChar == '\n')
        {
            switch (received_chars[0])
            {
            case 'q':
                received_chars.remove(0, 1);
                // Support q1..q4 format
                if (received_chars.length() > 0 && isDigit(received_chars[0]))
                {
                    int motorIndex = received_chars[0] - '0';
                    received_chars.remove(0, 1);
                    double value = received_chars.toFloat();
                    if (motorIndex == 1)
                        w1_ref = value;
                    else if (motorIndex == 2)
                        w2_ref = value;
                    else if (motorIndex == 3)
                        w3_ref = value;
                    else if (motorIndex == 4)
                        w4_ref = value;
                }
                else
                {
                    // Legacy: q<value> applies to motor 1
                    w1_ref = received_chars.toFloat();
                }
                break;
            default:
                break;
            }
            received_chars = "";
        }
    }
}
