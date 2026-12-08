#ifdef __TUNE_VEL__

#include <Arduino.h>
#include <Wire.h>
#include <simplesmartmotor.h>

#include "chassis_params.h"
#include "teleplot.h"

#define MS_PER_SEC 1000UL

SimpleSmartMotor motor(Wire, LEFT_MOTOR_ADDR);   // left motor
SimpleSmartMotor motor1(Wire, RIGHT_MOTOR_ADDR); // right motor

// write_rpm(0) calls home() in the library, so the "stopped" setpoint is a tiny value
const uint8_t rpm_num = 2;
float rpms[rpm_num] = {0.0, 60.0}; // Set target rpm
uint8_t rpm_idx = 0;               // Index of the current target rpm
uint32_t print_time_sec = 1;       // Print time in seconds
uint8_t delay_time_sec = .5;       // Print time in seconds

void setup()
{
    Serial.begin(115200);
    while (!Serial)
        ;

    Wire.begin();   // Init master i2c device
    motor.begin();  // Init smartmotor
    motor1.begin(); // Init smartmotor

    motor.tune_vel_pid(VEL_KP, VEL_KI, VEL_KD);  //  Tune velocity controller
    motor1.tune_vel_pid(VEL_KP, VEL_KI, VEL_KD); //  Tune velocity controller

    motor.write_rpm(LEFT_MOTOR_SIGN * rpms[rpm_idx]);   //  Reset speed
    motor1.write_rpm(RIGHT_MOTOR_SIGN * rpms[rpm_idx]); //  Reset speed

    delay(2500); // Wait for 2.5 seconds
    tp::log(F("Velocity tuning ready"));
}

void loop()
{
    rpm_idx = (rpm_idx + 1) % rpm_num;                  // Increment rpm index
    motor.write_rpm(LEFT_MOTOR_SIGN * rpms[rpm_idx]);   // Write target rpm
    motor1.write_rpm(RIGHT_MOTOR_SIGN * rpms[rpm_idx]); // Write target rpm

    uint32_t start_time = millis();
    while (millis() - start_time <= print_time_sec * MS_PER_SEC)
    {
        delay(20); // Wait 20 ms before next print
        static float dist_x = 0;
        dist_x += motor.read_feedback() / 60 * 20 / 1000.0;
        tp::plot(F("target_rpm"), rpms[rpm_idx], 1);                            // target rpm
        tp::plot(F("left_rpm"), LEFT_MOTOR_SIGN * motor.read_feedback(), 1);    // left rpm
        tp::plot(F("right_rpm"), RIGHT_MOTOR_SIGN * motor1.read_feedback(), 1); // right rpm
        tp::plot(F("ROTATIONS"), dist_x, 1);
    }

    delay(delay_time_sec * MS_PER_SEC);
}
#endif
