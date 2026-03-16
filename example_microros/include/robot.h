#ifndef __FISHBOT_H__
#define __FISHBOT_H__
/* ESP32 */
#include <WiFi.h>
#include <Esp32PcntEncoder.h>
#include <Esp32McpwmMotor.h>
#include <PidController.h>
#include <Kinematics.h>

#include <ImuDriver.h>

/* MicroROS */
#include <micro_ros_platformio.h>
#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>
#include <rclc_parameter/rclc_parameter.h>
#include <nav_msgs/msg/odometry.h>
#include <geometry_msgs/msg/twist.h>

#include <micro_ros_utilities/type_utilities.h>
#include <micro_ros_utilities/string_utilities.h>
#include "micro_ros_transport_serial.h"
#include "micro_ros_transport_wifi_udp.h"
#include "sensor_msgs/msg/imu.h"

#include "robotlog.h"
#include "robot_config.h"
#include "robot_display.h"
#include "robot_utils.h"
 
#define RCSOFTCHECK(fn)                                                                           \
    {                                                                                             \
        rcl_ret_t temp_rc = fn;                                                                   \
        if ((temp_rc != RCL_RET_OK))                                                              \
        {                                                                                         \
            robotlog_debug("ros2",                                                                 \
                          "Failed status on line %d: %d. Continuing.\n", __LINE__, (int)temp_rc); \
        }                                                                                         \
    }

#define EXECUTE_EVERY_N_MS(MS, X)          \
    do                                     \
    {                                      \
        static volatile int64_t init = -1; \
        if (init == -1)                    \
        {                                  \
            init = millis();               \
        }                                  \
        if (millis() - init > MS)          \
        {                                  \
            X;                             \
            init = millis();               \
        }                                  \
    } while (0);

bool setup_robot();
bool setup_robot_transport();

// 创建和销毁robot传输配置
bool create_robot_transport();
bool destory_robot_transport();

void loop_robot_control();
void loop_robot_transport();

bool microros_setup_transport_udp_client_();
bool microros_setup_transport_serial_(HardwareSerial& serial);

void callback_sensor_publisher_timer_(rcl_timer_t *timer, int64_t last_call_time);
void callback_twist_subscription_(const void *msgin);
void callback_config_service_(const void *req, void *res);

#endif // __FISHBOT_H__