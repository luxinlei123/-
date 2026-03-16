#include <Arduino.h>

#define LED1_PIN 12
#define LED2_PIN 13

void setup() {
  // 初始化串口
  Serial.begin(115200);
  // 设置12 ，13 引脚为输出模式
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  // 初始化LED1 为低电平，LED2 为低电平
  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
}

void loop() {
  // 切换LED1 状态
  digitalWrite(LED1_PIN, HIGH);
  // 切换LED2 状态
  digitalWrite(LED2_PIN, LOW);
  // 延时100毫秒
  delay(500);

   // 切换LED1 状态
  digitalWrite(LED1_PIN, LOW);
  // 切换LED2 状态
  digitalWrite(LED2_PIN, HIGH);
  // 延时100毫秒
  delay(500);
}
