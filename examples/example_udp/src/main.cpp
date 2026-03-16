#include <Arduino.h>
#include <WiFi.h>
// 导入头文件
#include <WiFiUdp.h>
// 创建WiFiUdp对象
WiFiUDP udp;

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

  // 初始化UDP 端口号一般要大于2048 小于65535 
  // 2048以内的端口号一般都是被系统占用的
  udp.begin(8887); // 目标电脑的端口号
  Serial.println("UDP server started on port 8888");

}

int count = 0;

void loop() {
  // 如果wifi断开连接了，我们需要重新连接wifi
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected. Reconnecting...");
    WiFi.reconnect();
    delay(1000);
  }

  // 发送数据包
  // 开始准备数据包
  udp.beginPacket("192.168.1.134", 8888); // 目标电脑的IP地址和端口号
  // 写入数据
  udp.println("Hello, Icheima" + String(count)); 
  // 数据真的发送出去了
  udp.endPacket();

  count++;
  delay(1000);
}

