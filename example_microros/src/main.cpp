
#include <Arduino.h>
#include "robot.h"

void robot_loop_transport_task(void *param)
{
  setup_robot_transport();
  while (true)
  {
    loop_robot_transport();
  }
}

void setup()
{
  setup_robot();
  xTaskCreatePinnedToCore(robot_loop_transport_task, "transport_task", 10240, NULL, 1, NULL, 0);
}

void loop()
{
  delay(10);
  loop_robot_control();
}
