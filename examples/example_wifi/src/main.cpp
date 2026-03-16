#include <Arduino.h>
#include <WiFi.h>



void setup() {
  // 初始化串口通信
  Serial.begin(115200);
  // 连接到WiFi网络
  WiFi.begin("BES", "3.1415926");
  // 等待连接成功
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
  // 打印当前ESP32获取到的IP地址
  Serial.println("IP Address: " + WiFi.localIP().toString());

}

void loop() {
  // 如果wifi断开连接了，我们需要重新连接wifi
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected. Reconnecting...");
    WiFi.reconnect();
    delay(1000);
  }
}

