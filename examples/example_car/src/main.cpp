#include <Arduino.h>
#include "Led.h"
#include "Motors.h"
#include "Esp32PcntEncoder.h"
#include "PidController.h"
#include <MPU6050_light.h>
#include <cstdint>
#include "Kinematics.h"
MPU6050 mpu(Wire);


#define LED_PIN 48
// 创建一个Led对象，引脚为LED_PIN
Led led(LED_PIN);
// 创建一个Motors对象
Motors motors;

Esp32PcntEncoder encoders[2]; // 创建一个数组用于存储两个编码器

PidController pid0;
PidController pid1;
Kinematics kinematics;

void test_imu_init(){
  // 设置I2C引脚，sda=1 scl=2
  Wire.begin(1,2);
  
  byte status = mpu.begin();
  Serial.print(F("LSM6D status: "));
  Serial.println(status);
  while(status!=0){ } // stop everything if could not connect to MPU6050
  
  Serial.println(F("Calculating offsets, do not move LSM6D"));
  delay(1000);
  mpu.calcOffsets(true,true); // gyro and accelero
  Serial.println("Done!\n");
  
}

unsigned long timer = 0;
void test_imu_update(){
  mpu.update();

  if(millis() - timer > 1000){ // print data every second
    Serial.print(F("TEMPERATURE: "));Serial.println(mpu.getTemp());
    Serial.print(F("ACCELERO  X: "));Serial.print(mpu.getAccX());
    Serial.print("\tY: ");Serial.print(mpu.getAccY());
    Serial.print("\tZ: ");Serial.println(mpu.getAccZ());
  
    Serial.print(F("GYRO      X: "));Serial.print(mpu.getGyroX());
    Serial.print("\tY: ");Serial.print(mpu.getGyroY());
    Serial.print("\tZ: ");Serial.println(mpu.getGyroZ());
  
    Serial.print(F("ACC ANGLE X: "));Serial.print(mpu.getAccAngleX());
    Serial.print("\tY: ");Serial.println(mpu.getAccAngleY());
    
    Serial.print(F("ANGLE     X: "));Serial.print(mpu.getAngleX());
    Serial.print("\tY: ");Serial.print(mpu.getAngleY());
    Serial.print("\tZ: ");Serial.println(mpu.getAngleZ());
    Serial.println(F("=====================================================\n"));
    timer = millis();
  }
}


void setup() {
  //初始化串口
  Serial.begin(115200);
  // 初始化Led对象
  led.set_state(0);

  // 添加电机
  motors.add_motor(0, 15, 7);
  motors.add_motor(1, 18, 8);
  motors.set_speed(0, 0); //-100 - 100

  if (!encoders[0].init(0,16,17)) {
    Serial.println("Failed to initialize encoder!");
  }
  encoders[1].init(1,20,19);

  motors.set_speed(1, 60); //-100 - 100



  pid0.update_params(0.62, 0.135, 0.0);
  pid1.update_params(0.62, 0.135, 0.0);
  

  // test_imu_init();


  float linear_vel, angular_vel, v_left, v_right;
  kinematics.forward(30, 30, linear_vel, angular_vel);
  Serial.println("linear_vel=" + String(linear_vel));
  Serial.println("angular_vel=" + String(angular_vel));

  // 测试运动学的逆解
  kinematics.inverse(30, 0.0, v_left, v_right);
  Serial.println("v_left=" + String(v_left));
  Serial.println("v_right=" + String(v_right));

  pid0.set_target(v_left);
  pid1.set_target(v_right);
}
void test_led(){
   // 点亮灯
  led.set_state(1);
  // 延时1秒
  delay(100);
  // 熄灭灯
  led.set_state(0);
  // 延时1秒
  delay(100);
}

void test_encoder(){
  // 电机转动一圈，会产生1930个脉冲信号
  int tick = encoders[0].getTicks();
  //Serial.println("tick=" + String(tick));
  int tick1 = encoders[1].getTicks();
  Serial.println("tick1=" + String(tick1));

  // 假设在一秒内，我们读取到20000个脉冲信号
  // 那么电机的转速是多少？
  // 转速 = 20000 / 1930 圈/秒 
  // 轮值的直径65mm 
  // 轮值的周长 = 2 * 3.14 * 65mm = 422.6mm
  // 电机的转速 = 20000 / 1930 圈/秒 = 10.47 圈/秒
  // 电机的转速 = 10.47 圈/秒 * 422.6mm/圈 = 436.8mm/秒

}

static float accumulated_error = 0;
static float last_error = 0;
void test_angle_pid(){
  // 目标是180度，目标编码器读数1930/2 = 965
  float target = 965;
  // 当前值
  float current = encoders[0].getTicks();
  // 计算误差
  float error = target - current;
  // 计算累计误差
  accumulated_error += error;
  // 限制累计误差的最大值 
  if(accumulated_error > 3000){
    accumulated_error = 3000;
  }
  if(accumulated_error < -3000){
    accumulated_error = -3000;
  }


  // 计算误差的变化
  float error_diff = error - last_error;
  // 计算PID输出
  float kp = 0.5;
  float ki = 0.008;
  float kd = 0.0;
  float pid_output = kp * error + ki * accumulated_error + kd * error_diff;
  // 更新上一次的误差
  last_error = error;
  // 打印PID输出
  Serial.println("pid_output=" + String(pid_output));
  Serial.println("error=" + String(error));
  Serial.println("current=" + String(current));
  // 限制pid输出在-100到100之间
  if(pid_output > 100){
    pid_output = 100;
  }
  if(pid_output < -100){
    pid_output = -100;
  }

  if(error < 30 && error > -30){
    pid_output = 0;
  }

  // 设置电机速度
  motors.set_speed(0, pid_output);
}

int32_t last_ticks = 0;
void test_speed_pid(){
   // 目标速度
   float target_speed = 30;
   // 当前速度   每10ms,脉冲数量变化量
   float current_speed = encoders[0].getTicks() - last_ticks;
   /**
      轮子直径：65mm
      轮值的周长 = 3.14 * 65mm 
      轮子转一圈脉冲数量：1930
      每个脉冲对应的长度：3.14*65mm/1930 = 0.10575mm
      current_speed * 0.10575mm / 每10ms
                30 * 0.10575 mm / 0.01s
                317.25mm/s
             */ 


   // 更新上一次的编码器读数
   last_ticks = encoders[0].getTicks();

   // 计算误差
   float error = target_speed - current_speed;
   // 计算累计误差
   accumulated_error += error;
   // 限制累计误差的最大值 
   if(accumulated_error > 3000){
     accumulated_error = 3000;
   }
   if(accumulated_error < -3000){
     accumulated_error = -3000;
   }
   // 计算误差的变化
   float error_diff = error - last_error;
   // 计算PID输出
   float kp = 6;
   float ki = 0.04;
   float kd = 0.0;
   float pid_output = kp * error + ki * accumulated_error + kd * error_diff;
   // 更新上一次的误差
   last_error = error;
   // 打印PID输出
   Serial.println("pid_output=" + String(pid_output));
   Serial.println("error=" + String(error));
   Serial.println("current_speed=" + String(current_speed));

   // 限制输出在-100到100之间
   if(pid_output > 100){
     pid_output = 100;
   }
   if(pid_output < -100){
     pid_output = -100;
   }
   // 设置电机速度
   motors.set_speed(0, pid_output);
}

void test_pid_controller(){

  // 速度控制，将当前的速度传进去
  float current_speed = encoders[0].getTicks() - last_ticks;

  // 将当前速度转换为mm/s
  /**
      轮子直径：65mm
      轮值的周长 = 3.14 * 65mm 
      轮子转一圈脉冲数量：1930
      每个脉冲对应的长度：3.14*65mm/1930 = 0.10575mm
      current_speed * 0.10575mm / 每10ms
                30 * 0.10575 mm / 0.01s
                317.25mm/s
             */ 
  current_speed *= 10.575;

  float pid_output = pid0.update(current_speed);
  // 更新上一次的读数
  last_ticks = encoders[0].getTicks();
  // 设置电机速度
  motors.set_speed(0, pid_output);

  // 打印当前误差
  Serial.println("current_speed =" + String(current_speed) + " mm/s");
}

int32_t last_left_ticks = 0;
int32_t last_right_ticks = 0;
void test_pid_controller2(){

  // 速度控制，将当前的速度传进去
  float current_speed_left = encoders[0].getTicks() - last_left_ticks;
  float current_speed_right = encoders[1].getTicks() - last_right_ticks;

  // 将当前速度转换为mm/s
  /**
      轮子直径：65mm
      轮值的周长 = 3.14 * 65mm 
      轮子转一圈脉冲数量：1930
      每个脉冲对应的长度：3.14*65mm/1930 = 0.10575mm
      current_speed * 0.10575mm / 每10ms
                30 * 0.10575 mm / 0.01s
                317.25mm/s
             */ 
  current_speed_left *= 10.575;
  current_speed_right *= 10.575;

  float pid_left_output = pid0.update(current_speed_left);
  float pid_right_output = pid1.update(current_speed_right);

  // 更新上一次的读数
  last_left_ticks = encoders[0].getTicks();
  last_right_ticks = encoders[1].getTicks();
  // 设置电机速度
  motors.set_speed(0, pid_left_output);
  motors.set_speed(1, pid_right_output);

  kinematics.update_odom(current_speed_left, current_speed_right);
  // 打印当前误差
  Serial.println("current_speed_left =" + String(current_speed_left) + " mm/s");
  Serial.println("current_speed_right =" + String(current_speed_right) + " mm/s");
  // 打印当前里程计信息
  Serial.println("x=" + String(kinematics._odom.x) + " mm");
  Serial.println("y=" + String(kinematics._odom.y) + " mm");
  Serial.println("theta=" + String(kinematics._odom.theta) + " rad");
}

void loop() {
  //test_encoder(); 
  //test_angle_pid();
  //test_speed_pid();
  test_pid_controller2();
  //test_imu_update();
  // 每隔10ms更新一次里程计
  // kinematics.update_odom(v_left, v_right);
  delay(10);
}
