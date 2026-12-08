#pragma once
#include <Arduino.h>

// --- Drive mode -------------------------------------------------------------
enum class DriveMode : uint8_t
{
    POSITION,
    VELOCITY,
};

const DriveMode DRIVE_MODE = DriveMode::POSITION;

// --- Chassis Dementions------------------------------------------------------
const float LEFT_WHEEL_RADIUS_CM = 3.5;
const float RIGHT_WHEEL_RADIUS_CM = 3.5;
const float TRACK_WIDTH_CM = 10.45; // 9.3

// --- Motor setup ------------------------------------------------------------
const uint8_t LEFT_MOTOR_ADDR = 0x0A;
const uint8_t RIGHT_MOTOR_ADDR = 0x0B;

const float LEFT_MOTOR_SIGN = 1.0;
const float RIGHT_MOTOR_SIGN = -1.0;

// --- Motion Profile ---------------------------------------------------------
const float MAX_VEL = 20.0;   // for pose driving
const float MAX_ACCEL = 16.0; // for pose driving

const float MAX_VEL_TURN = 5.0;   // for pose turn
const float MAX_ACCEL_TURN = 4.0; // for pose turn

const float SETTLE_TIME_S = 0.5;

// --- Motor PID gains --------------------------------------------------------
// const float POS_KP = 1.0;
// const float POS_KI = 0.01;
// const float POS_KD = 0.05;
const float POS_KP = 5.0;
const float POS_KI = 10.0;
const float POS_KD = 0.0;

const float VEL_KP = 5.0;
const float VEL_KI = 60.0;
const float VEL_KD = 0.0;

const float VEL_MIN_RPM = 8.0;

// --- Tune Parms -------------------------------------------------------------

const float turn_rotations = 10.0;
const float drive_dist = 200.0;

const int loop_cnt_to_print = 2;
