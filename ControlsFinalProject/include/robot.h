#pragma once

#include "chassis.h"
#include "robot_params.h"

#include "FSM.h"

class Robot
{
protected:
    enum ROBOT_STATE
    {
        RS_E_STOP,
        RS_IDLE,
        RS_DRIVE_OUT,
        RS_TURN180,
        RS_DRIVE_BACK,
        RS_DONE,
#ifdef __TUNE_TURN__
        RS_TUNE_TURN, // turn 10 rotations
#endif
#ifdef __TUNE_DRIVE__
        RS_TUNE_DRIVE, // drive 10 m
#endif
    };

    enum ROBOT_EVENT
    {
        EVT_START,
        EVT_STOP,
        EVT_DRIVE_DONE,
        EVT_TURN_DONE,
        EVT_SET_ESTOP,
        EVT_RESET_ESTOP,
    };

    // -------------------------- FSM State Actions ---------------------------
    // --- ESTOP ----------------------
    class EStopState : public StateActions
    {
        Robot &robot;

    public:
        EStopState(Robot &r) : robot(r) {}
        void enter() override;
        void update() override;
        void exit() override;
    };

    // --- IDLE -----------------------
    class IdleState : public StateActions
    {
        Robot &robot;

    public:
        IdleState(Robot &r) : robot(r) {}
        void enter() override;
    };

    // --- DONE -----------------------
    class DoneState : public StateActions
    {
        Robot &robot;

    public:
        DoneState(Robot &r) : robot(r) {}
        void enter() override;
    };

    // --- DRIVE ----------------------
    class DriveState : public StateActions
    {
        Robot &robot;
        float dist_to_drive = 0.0;
        ROBOT_EVENT doneEvent;

    public:
        DriveState(Robot &r, float dist, ROBOT_EVENT done) : robot(r), dist_to_drive(dist), doneEvent(done) {}
        void enter() override;
        void update() override;
        void exit() override;
    };

    // --- TURN -----------------------
    class TurnState : public StateActions
    {
        Robot &robot;
        float turnDeg = 0.0;
        ROBOT_EVENT doneEvent;

    public:
        TurnState(Robot &r, float angle, ROBOT_EVENT done) : robot(r), turnDeg(angle), doneEvent(done) {}
        void enter() override;
        void update() override;
        void exit() override;
    };

    // --- REG ------------------------
    FiniteStateMachine<ROBOT_STATE, ROBOT_EVENT> fsm{RS_IDLE};

    EStopState sEStop{*this};
    IdleState sIdle{*this};
    DoneState sDone{*this};

    DriveState sDriveOut{*this, 100.0, EVT_DRIVE_DONE};
    TurnState sTurn180{*this, 180.0, EVT_TURN_DONE};
    DriveState sDriveBack{*this, 100.0, EVT_DRIVE_DONE};

#ifdef __TUNE_TURN__
    TurnState sTuneTurn{*this, 360.0 * turn_rotations, EVT_TURN_DONE};
#endif
#ifdef __TUNE_DRIVE__
    DriveState sTuneDrive{*this, drive_dist, EVT_DRIVE_DONE};
#endif

    // -------------------------- Hardware --------------------------
    Chassis chassis;
    bool autoStarted = false;

public:
    Robot(void) {}

    void RobotLoop(void);

    void InitializeRobot(void);

protected:
    void BuildFSM(void);
};