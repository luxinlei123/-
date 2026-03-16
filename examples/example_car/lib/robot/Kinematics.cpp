#include "Kinematics.h"
#include <cmath>

// 构造函数
Kinematics::Kinematics(){
  _wheel_radius = 65.0/2; // 50mm
  _wheel_distance = 175; // 175mm
}

// 运动学正解
void Kinematics::forward(float v_left, float v_right, float& linear_vel, float& angular_vel){
  linear_vel =  (v_left + v_right)*0.5;
  angular_vel =  (v_right - v_left) / _wheel_distance;
}

// 运动学逆解
void Kinematics::inverse(float linear_vel, float angular_vel, float& v_left, float& v_right){
  v_left = linear_vel - angular_vel * _wheel_distance * 0.5;
  v_right = linear_vel + angular_vel * _wheel_distance * 0.5;
}
// 更新机器人里程计信息
void Kinematics::update_odom(float v_left, float v_right){
  //   线速度            角速度
  float linear_vel, angular_vel;
  forward(v_left, v_right, linear_vel, angular_vel);
  
  float dt = 0.01; // 20ms

  // 计算机器人在x轴上的位置变化
   _odom.x += linear_vel * cos(_odom.theta) * dt;
  // 计算机器人在y轴上的位置变化
  _odom.y += linear_vel * sin(_odom.theta) * dt;
  // 计算机器人的角度变化
  _odom.theta += angular_vel * dt;
  
  // 更新机器人的线速度和角速度
  _odom.v = linear_vel;
  _odom.w = angular_vel;
}
