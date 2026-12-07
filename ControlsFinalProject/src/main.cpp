#include <Arduino.h>

#if defined(__TUNE_POS__) || defined(__TUNE_VEL__)
#else

#include "robot.h"

Robot robot;

void setup()
{
  Serial.begin(115200);

#ifdef __SETUP_DEBUG__
  while (!Serial)
  {
    delay(5);
  }
#endif

  robot.InitializeRobot();
}

void loop()
{
  robot.RobotLoop();
}
#endif
