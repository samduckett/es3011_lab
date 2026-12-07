#include "chassis.h"
#include "teleplot.h"

static float safeRpm(float rpm) { return fabsf(rpm) < 0.05f ? 0.05f : rpm; }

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
    Startsection(distCm < 0 ? -1 : 1, 0, fabsf(distCm));
}

void Chassis::StartTurn(float deg)
{
    float arc = fabsf(deg) * PI / 180.0f * TRACK_WIDTH_CM / 2.0f; // per wheel
    Startsection(0, deg < 0 ? -1 : 1, arc);
}

void Chassis::Startsection(float fwd, float ang, float mag)
{
    sectionFwd = fwd;
    sectionAng = ang;
    if (DRIVE_MODE == DriveMode::POSITION)
    {
        leftStartDeg = LEFT_MOTOR_SIGN * leftMotor.read_feedback();
        rightStartDeg = RIGHT_MOTOR_SIGN * rightMotor.read_feedback();
    }
    profile.plan(mag, MAX_VEL, MAX_ACCEL);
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
        leftMotor.write_rpm(safeRpm(LEFT_MOTOR_SIGN * withMinRpm(lVel * leftCmsToRpm)));
        rightMotor.write_rpm(safeRpm(RIGHT_MOTOR_SIGN * withMinRpm(rVel * rightCmsToRpm)));
    }

    if (++tickCount >= 2)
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

    if (DRIVE_MODE == DriveMode::VELOCITY)
    {
        // feedback is already rpm
        tp::plot(F("left_rpm"), l, 1);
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
    float dt = 2 * CONTROL_LOOP_PERIOD_MS / 1000.0f; // time between prints
    tp::plot(F("left_enc_deg"), l, 1);
    tp::plot(F("right_enc_deg"), r, 1);
    tp::plot(F("left_enc_cm"), l / (2.0 * LEFT_WHEEL_RADIUS_CM * PI), 1);
    tp::plot(F("right_enc_cm"), r / (2.0 * RIGHT_WHEEL_RADIUS_CM * PI), 1);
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
        leftMotor.write_rpm(safeRpm(0));
        rightMotor.write_rpm(safeRpm(0));
    }
    else
    {
        // hold the current wheel position
        leftMotor.write_angle(leftMotor.read_feedback());
        rightMotor.write_angle(rightMotor.read_feedback());
    }
}
