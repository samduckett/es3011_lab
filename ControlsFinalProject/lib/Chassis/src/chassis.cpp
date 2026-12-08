#include "chassis.h"
#include "teleplot.h"

static float withMinRpm(float rpm)
{
    if (fabsf(rpm) < 0.05f)
        return rpm;
    if (fabsf(rpm) < VEL_MIN_RPM)
        return rpm > 0 ? VEL_MIN_RPM : -VEL_MIN_RPM;
    return rpm;
}

void Chassis::InititalizeChassis(void)
{
    Wire.begin();
    leftMotor.begin();
    rightMotor.begin();

    leftMotor.tune_pos_pid(POS_KP, POS_KI, POS_KD);
    rightMotor.tune_pos_pid(POS_KP, POS_KI, POS_KD);
    leftMotor.tune_vel_pid(VEL_KP, VEL_KI, VEL_KD);
    rightMotor.tune_vel_pid(VEL_KP, VEL_KI, VEL_KD);

    rightMotor.home();
    leftMotor.home();
}

void Chassis::StartDrive(float distCm)
{
    sectionFwd = (distCm < 0 ? -1 : 1);
    sectionAng = 0;

    if (DRIVE_MODE == DriveMode::POSITION)
    {
        leftStartDeg = LEFT_MOTOR_SIGN * leftMotor.read_feedback();
        rightStartDeg = RIGHT_MOTOR_SIGN * rightMotor.read_feedback();
    }
    profile.plan(fabsf(distCm), MAX_VEL, MAX_ACCEL);
    sectionStartMs = millis();
    moving = true;
}

void Chassis::StartTurn(float deg)
{
    sectionFwd = 0;
    sectionAng = deg < 0 ? -1 : 1;
    if (DRIVE_MODE == DriveMode::POSITION)
    {
        leftStartDeg = LEFT_MOTOR_SIGN * leftMotor.read_feedback();
        rightStartDeg = RIGHT_MOTOR_SIGN * rightMotor.read_feedback();
    }
    profile.plan(fabsf(deg) * PI / 180.0f * TRACK_WIDTH_CM / 2.0f, MAX_VEL_TURN, MAX_ACCEL_TURN);
    sectionStartMs = millis();
    moving = true;
}

void Chassis::Runsection(uint32_t now)
{
    float time = (now - sectionStartMs) / 1000.0f;
    float pos = profile.position(time);
    float vel = profile.velocity(time);

    float lPos = (sectionFwd - sectionAng) * pos;
    float rPos = (sectionFwd + sectionAng) * pos;

    float lVel = (sectionFwd - sectionAng) * vel;
    float rVel = (sectionFwd + sectionAng) * vel;

    if (DRIVE_MODE == DriveMode::POSITION)
    {
        leftMotor.write_angle(LEFT_MOTOR_SIGN * (leftStartDeg + lPos / LeftCmPerDeg()));
        rightMotor.write_angle(RIGHT_MOTOR_SIGN * (rightStartDeg + rPos / RightCmPerDeg()));
    }
    else
    {
        float leftCmsToRpm = 60.0f / (2.0f * PI * LEFT_WHEEL_RADIUS_CM);
        float rightCmsToRpm = 60.0f / (2.0f * PI * RIGHT_WHEEL_RADIUS_CM);
        leftMotor.write_rpm(LEFT_MOTOR_SIGN * withMinRpm(lVel * leftCmsToRpm));
        rightMotor.write_rpm(RIGHT_MOTOR_SIGN * withMinRpm(rVel * rightCmsToRpm));
    }

    if (++tickCount >= loop_cnt_to_print)
    {
        tickCount = 0;
        LogWheels(lPos, rPos, lVel, rVel);
    }

    if (time >= profile.duration() + SETTLE_TIME_S)
        FullStop();
}

void Chassis::LogWheels(float lPos, float rPos, float lVel, float rVel)
{
    tp::plot(F("left_pos_cmd_cm"), lPos);
    tp::plot(F("right_pos_cmd_cm"), rPos);
    tp::plot(F("left_vel_cmd_cms"), lVel);
    tp::plot(F("right_vel_cmd_cms"), rVel);

    float l = LEFT_MOTOR_SIGN * leftMotor.read_feedback();
    float r = RIGHT_MOTOR_SIGN * rightMotor.read_feedback();

    float dt = loop_cnt_to_print * CONTROL_LOOP_PERIOD_MS / 1000.0f;

    if (DRIVE_MODE == DriveMode::VELOCITY)
    {
        static float dist_x = 0.0;
        dist_x += l / 60 * dt * LEFT_WHEEL_RADIUS_CM * PI * 2;
        // feedback is already rpm
        tp::plot(F("left_rpm"), l, 1);
        tp::plot(F("left_cms"), l / (60.0f / (2.0f * PI * LEFT_WHEEL_RADIUS_CM)), 1);
        tp::plot(F("left_rpm_dist_cm"), dist_x, 1);
        tp::plot(F("right_rpm"), r, 1);
        return;
    }

    // feedback is degrees: the speed is the change in angle between prints
    float prevL = leftEncDeg, prevR = rightEncDeg;
    leftEncDeg = l;
    rightEncDeg = r;
    if (!encInit)
    {
        prevL = l;
        prevR = r;
        encInit = true;
    }

    tp::plot(F("left_enc_deg"), l, 1);
    tp::plot(F("right_enc_deg"), r, 1);
    tp::plot(F("left_enc_cm"), l / 360 * (2.0 * LEFT_WHEEL_RADIUS_CM * PI), 1);
    tp::plot(F("right_enc_cm"), r / 360.0 * (2.0 * RIGHT_WHEEL_RADIUS_CM * PI), 1);
    tp::plot(F("left_rpm"), (l - prevL) / dt / 6.0f, 1);
    tp::plot(F("right_rpm"), (r - prevR) / dt / 6.0f, 1);
}

bool Chassis::SpinOnce(void)
{
    uint32_t now = millis();
    if (now - lastTickMs < CONTROL_LOOP_PERIOD_MS)
        return false;
    lastTickMs = now;

    if (moving)
        Runsection(now);

    return true;
}

void Chassis::FullStop(void)
{
    moving = false;
    if (DRIVE_MODE == DriveMode::VELOCITY)
    {
        leftMotor.write_rpm(0);
        rightMotor.write_rpm(0);
    }
    else
    {
        // hold the current wheel position
        leftMotor.write_angle(leftMotor.read_feedback());
        rightMotor.write_angle(rightMotor.read_feedback());
    }
}
