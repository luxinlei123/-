#include <Arduino.h>  
#include <Preferences.h>

// 定义Preferences对象
Preferences prefs;

void setup() {
  // 初始化串口通信
  Serial.begin(115200);


  // 初始化Preferences对象
  prefs.begin("config", false);
  // 保存默认参数
  prefs.putInt("battery_pin", 9);
  // 保存wifi账号
  prefs.putString("wifi_ssid", "xiaoxie");
  // 保存wifi密码
  prefs.putString("wifi_password", "12345678");
}

void loop() {
  // 读取数据                      key           默认值
  int battery_pin = prefs.getInt("battery_pin", 9);
  String wifi_ssid = prefs.getString("wifi_ssid", "");
  String wifi_password = prefs.getString("wifi_password", "");
  // 打印数据
  Serial.println("battery_pin: " + String(battery_pin));
  Serial.println("wifi_ssid: " + wifi_ssid);
  Serial.println("wifi_password: " + wifi_password);

  // 延时1秒
  delay(1000);
}

