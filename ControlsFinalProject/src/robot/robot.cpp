#include "robot.h"
#include "teleplot.h"

void Robot::InitializeRobot(void)
{
    tp::log(F("Initializing Robot"));

    chassis.InititalizeChassis();

    BuildFSM();
    fsm.start();
}

void Robot::BuildFSM(void)
{
    fsm.setLogger([](const char *msg)
                  { tp::log(msg); });

    fsm.addStateAction(RS_E_STOP, &sEStop, F("estop"));
    fsm.addStateAction(RS_IDLE, &sIdle, F("idle"));
    fsm.addStateAction(RS_DRIVE_OUT, &sDriveOut, F("drive_out"));
    fsm.addStateAction(RS_TURN180, &sTurn180, F("turn180"));
    fsm.addStateAction(RS_DRIVE_BACK, &sDriveBack, F("drive_back"));
    fsm.addStateAction(RS_DONE, &sDone, F("done"));
#ifdef __TUNE_TURN__
    fsm.addStateAction(RS_TUNE_TURN, &sTuneTurn, F("tune_turn"));
#endif
#ifdef __TUNE_DRIVE__
    fsm.addStateAction(RS_TUNE_DRIVE, &sTuneDrive, F("tune_drive"));
#endif

    fsm.setEventName(EVT_START, F("start"));
    fsm.setEventName(EVT_STOP, F("stop"));
    fsm.setEventName(EVT_DRIVE_DONE, F("drive_done"));
    fsm.setEventName(EVT_TURN_DONE, F("turn_done"));
    fsm.setEventName(EVT_SET_ESTOP, F("set_estop"));
    fsm.setEventName(EVT_RESET_ESTOP, F("reset_estop"));

    ROBOT_STATE e_stop_states[] = {RS_IDLE, RS_DRIVE_OUT, RS_TURN180, RS_DRIVE_BACK, RS_DONE};
    fsm.addTransition(e_stop_states, EVT_SET_ESTOP, RS_E_STOP);
    fsm.addTransition(RS_E_STOP, EVT_RESET_ESTOP, RS_IDLE);

    ROBOT_STATE moving[] = {RS_DRIVE_OUT, RS_TURN180, RS_DRIVE_BACK};
    fsm.addTransition(moving, EVT_STOP, RS_IDLE);

#if !defined(__TUNE_TURN__) && !defined(__TUNE_DRIVE__)
    fsm.addTransition(RS_IDLE, EVT_START, RS_DRIVE_OUT);
#endif

    fsm.addTransition(RS_DRIVE_OUT, EVT_DRIVE_DONE, RS_TURN180);
    fsm.addTransition(RS_TURN180, EVT_TURN_DONE, RS_DRIVE_BACK);
    fsm.addTransition(RS_DRIVE_BACK, EVT_DRIVE_DONE, RS_DONE);

#ifdef __TUNE_TURN__
    fsm.addTransition(RS_IDLE, EVT_START, RS_TUNE_TURN);
    fsm.addTransition(RS_TUNE_TURN, EVT_TURN_DONE, RS_DONE);
    fsm.addTransition(RS_TUNE_TURN, EVT_STOP, RS_IDLE);
    fsm.addTransition(RS_TUNE_TURN, EVT_SET_ESTOP, RS_E_STOP);
#endif
#ifdef __TUNE_DRIVE__
    fsm.addTransition(RS_IDLE, EVT_START, RS_TUNE_DRIVE);
    fsm.addTransition(RS_TUNE_DRIVE, EVT_DRIVE_DONE, RS_DONE);
    fsm.addTransition(RS_TUNE_DRIVE, EVT_STOP, RS_IDLE);
    fsm.addTransition(RS_TUNE_DRIVE, EVT_SET_ESTOP, RS_E_STOP);
#endif

    fsm.sendGraph(F("robot.fsm"));
}

void Robot::RobotLoop(void)
{
#if defined(__AUTO_START__) || defined(__TUNE_TURN__) || defined(__TUNE_DRIVE__)
    // start the run once, AUTO_START_MS after boot
    if (!autoStarted && millis() >= AUTO_START_MS)
    {
        autoStarted = true;
        fsm.processEvent(EVT_START);
    }
#endif

    if (chassis.SpinOnce())
    {
        fsm.update();
    }

    fsm.reportState(F("robot.fsm"));
}
