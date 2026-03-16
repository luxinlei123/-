#include "esp32-hal-adc.h"
#include <Arduino.h>

#define BATTERY_PIN 9
void setup() {
  // 初始化串口通信
  Serial.begin(115200);
  // 读取电池电压，设置为输入模式
  pinMode(BATTERY_PIN, INPUT);
  // 设置引脚分辨率为12位 2*12 = 4096 -0- 4095
  // 基准电压3.3v 3.3/1024=0.003   3.3/4096 = 0.0008203125v
  // 基准电压3.3v           ADC读数范围：0-4096
  //                       0 0v
  //                       2048 1.65v
  //                       4096 3.3v

  // 提升测量的精度
  analogReadResolution(12);
  // 设置衰减系数有什么作用？
  // 衰减系数是指在读取模拟信号时，将输入电压除以一个系数，以减小信号的幅度。
  // 衰减系数的作用是平衡输入信号的电压范围，确保在读取时不会超出Arduino的输入范围。
  // 例如，当输入电压为5V时，如果不使用衰减系数，直接读取可能会超出Arduino的输入范围（0-5V），导致测量结果不准确。
  // 而使用衰减系数可以将输入电压除以一个系数（如1.1V），将其缩小到0-4.5V的范围内，确保测量结果在Arduino的输入范围内。
  // 从而可以起到保护引脚的作用
  analogSetAttenuation(ADC_11db);
}

void loop() {
  // 读取电压值
  int adcValue = analogRead(BATTERY_PIN);
  // 读取毫伏电压
  float U2 = analogReadMilliVolts(BATTERY_PIN);
  
  // float voltage = 3.3 * adcValue/4096;
  float R1 = 100;
  float R2 = 10;
  
  float U  = U2 * (R1 + R2) / R2;
  // 打印电压值
  Serial.println("adcValue: " + String(adcValue) );
  Serial.println("U2 Voltage: " + String(U2) + "mv");
  Serial.println("U Voltage: " + String(U) + "mv");
  // 均值滤波：多次测量，计算平均值
  int numMeasurements = 10;
  float sum = 0.0;
  for (int i = 0; i < numMeasurements; i++) {
    U2 = analogReadMilliVolts(BATTERY_PIN);
    U  = U2 * (R1 + R2) / R2;
    sum += U;
  }
  float average = sum / numMeasurements;
  Serial.println("Average Voltage: " + String(average) + "mv");

  delay(1000);
}
