#ifdef __TUNE_POS__

#include <Arduino.h>
#include <Wire.h>
#include <simplesmartmotor.h>

#include "chassis_params.h"
#include "teleplot.h"

#define MS_PER_SEC 1000UL

SimpleSmartMotor motor(Wire, LEFT_MOTOR_ADDR);   // left motor
SimpleSmartMotor motor1(Wire, RIGHT_MOTOR_ADDR); // right motor

const uint8_t angle_num = 2;
float angles[angle_num] = {0.0f, 360.0f * 1}; // Set target angle
uint8_t angle_idx = 0;                        // Index of the current target angle
uint32_t print_time_sec = 4;                  // Print time in seconds
uint8_t delay_time_sec = 1;                   // Print time in seconds

void setup()
{
    Serial.begin(115200);
    while (!Serial)
        ;

    Wire.begin();   // Init master i2c device
    motor.begin();  // Init smartmotor
    motor1.begin(); // Init smartmotor

    motor.tune_pos_pid(POS_KP, POS_KI, POS_KD);  //  Tune position controller
    motor1.tune_pos_pid(POS_KP, POS_KI, POS_KD); //  Tune position controller

    motor.write_angle(LEFT_MOTOR_SIGN * angles[angle_idx]);   //  Reset position
    motor1.write_angle(RIGHT_MOTOR_SIGN * angles[angle_idx]); //  Reset position

    delay(2500); // Wait for 2.5 seconds
    tp::log(F("Position tuning ready"));
}

void loop()
{
    angle_idx = (angle_idx + 1) % angle_num;                  // Increment angle index
    motor.write_angle(LEFT_MOTOR_SIGN * angles[angle_idx]);   // Write target angle
    motor1.write_angle(RIGHT_MOTOR_SIGN * angles[angle_idx]); // Write target angle

    uint32_t start_time = millis();
    while (millis() - start_time <= print_time_sec * MS_PER_SEC)
    {
        tp::plot(F("target_deg"), angles[angle_idx], 1);                        // target angle
        tp::plot(F("left_deg"), LEFT_MOTOR_SIGN * motor.read_feedback(), 1);    // left angle
        tp::plot(F("right_deg"), RIGHT_MOTOR_SIGN * motor1.read_feedback(), 1); // right angle
        delay(20);                                                              // Wait 20 ms before next print
    }

    delay(delay_time_sec * MS_PER_SEC);
}
#endif
