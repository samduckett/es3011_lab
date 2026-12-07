#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <simplesmartmotor.h>

#include "chassis_params.h"
#include "motion_profile.h"

class Chassis
{
protected:
    SimpleSmartMotor leftMotor{Wire, LEFT_MOTOR_ADDR};
    SimpleSmartMotor rightMotor{Wire, RIGHT_MOTOR_ADDR};

    MotionProfile profile;

    bool moving = false;
    uint32_t sectionStartMs = 0;
    uint32_t lastTickMs = 0;

    float sectionFwd = 0;
    float sectionAng = 0;

    float leftStartDeg = 0;
    float rightStartDeg = 0;

    uint32_t tickCount = 0;
    bool encInit = false;
    float leftEncDeg = 0, rightEncDeg = 0;

public:
    static const uint16_t CONTROL_LOOP_PERIOD_MS = 20;

    void InititalizeChassis(void);

    void StartDrive(float distCm);
    void StartTurn(float deg);

    bool SpinOnce(void);

    bool MoveDone(void) const { return !moving; }
    void FullStop(void);

protected:
    // cm of travel per degree of wheel rotation, for each wheel
    static float LeftCmPerDeg(void) { return 2.0f * PI * LEFT_WHEEL_RADIUS_CM / 360.0f; }
    static float RightCmPerDeg(void) { return 2.0f * PI * RIGHT_WHEEL_RADIUS_CM / 360.0f; }

    void Startsection(float fwd, float ang, float mag);
    void Runsection(uint32_t now);

    void LogWheels(float lPos, float rPos, float lVel, float rVel);
};
