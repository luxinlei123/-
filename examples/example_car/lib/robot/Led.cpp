#include "Led.h"
#include <Arduino.h>

// 实现构造函数
Led::Led(int pin){
    // this 代表的是当前对象
    this->pin = pin;
    // 设置引脚为输出模式
    pinMode(this->pin, OUTPUT);
}

// 实现设置灯状态的函数 外部传1点亮，0熄灭
void Led::set_state(int state){
    // 设置引脚状态 低电平点亮，高电平熄灭
    digitalWrite(this->pin, !state);
    // 更新对象状态
    this->state = state;
}
