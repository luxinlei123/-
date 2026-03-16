#include <Arduino.h>

void setup() {
  // 初始化串口
  Serial.begin(115200);
  // 打印初始化完成
  Serial.println("setup done");
  // 初始化48号引脚为输出模式
  pinMode(48, OUTPUT);
  // 让48号引脚输出低电平
  digitalWrite(48, LOW);
}
void loop() {
  // 亮一秒
  digitalWrite(48, LOW);
  delay(1000);
  // 灭一秒
  digitalWrite(48, HIGH);
  delay(1000);
}
