#include "robot.h"
#include "teleplot.h"

// -------------------------- E-Stop --------------------------
void Robot::EStopState::enter()
{
    robot.chassis.FullStop();
}

void Robot::EStopState::update() {}
void Robot::EStopState::exit() {}

// -------------------------- Idle --------------------------
void Robot::IdleState::enter()
{
    robot.chassis.FullStop();
}

// -------------------------- Done --------------------------
void Robot::DoneState::enter()
{
    robot.chassis.FullStop();
}

// -------------------------- Drive State --------------------------
void Robot::DriveState::enter()
{
    tp::log(F("Driving cm"), dist_to_drive);
    robot.chassis.StartDrive(dist_to_drive);
}

void Robot::DriveState::update()
{
    if (robot.chassis.MoveDone())
        robot.fsm.processEvent(doneEvent);
}

void Robot::DriveState::exit() {}

// -------------------------- Turn State --------------------------
void Robot::TurnState::enter()
{
    tp::log(F("Turning deg"), turnDeg);
    robot.chassis.StartTurn(turnDeg);
}

void Robot::TurnState::update()
{
    if (robot.chassis.MoveDone())
        robot.fsm.processEvent(doneEvent);
}

void Robot::TurnState::exit() {}
