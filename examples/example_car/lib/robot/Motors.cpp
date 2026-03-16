#include "Motors.h"
#include <Arduino.h>
#include "driver/mcpwm.h"

Motors::Motors() {
    // 初始化电机
}
/**
esp32 自带mcpwm模块
导入头文件 #include "driver/mcpwm.h"
mcpwm unit_0
timer0
    分别对应pin1, pin2
timer1
    分别对应pin3, pin4
请你解释一下什么是PWM?
PWM（Pulse Width Modulation）是一种通过改变信号脉冲宽度来控制电子设备工作状态的技术。
在PWM信号中，高电平时间占总周期的比例（即占空比）可以被调整，从而改变输出信号的平均值。
例如，在一个5000Hz的PWM信号中，高电平时间占比为50%时，输出信号的平均值为2500Hz。
请举一个电压控制的例子
假设我们有一个电压控制的电机，它的电压范围为0V-12V。
我们可以使用PWM信号来控制电机的电压，从而改变电机的工作状态。
例如，在一个5000Hz的PWM信号中，高电平时间占比为25%时，输出信号的电压为3V。
当高电平时间占比为50%时，输出信号的电压为6V。
当高电平时间占比为75%时，输出信号的电压为9V。
当高电平时间占比为100%时，输出信号的电压为12V。
*/
void Motors::add_motor(int motor_id, int pin1, int pin2) {
    mcpwm_timer_t timer_id;
    // 添加电机
    if (motor_id == 0) {
        // 配置timer0
        timer_id = MCPWM_TIMER_0;
        mcpwm_gpio_init(MCPWM_UNIT_0, MCPWM0A, pin1);
        mcpwm_gpio_init(MCPWM_UNIT_0, MCPWM0B, pin2);
    } else if (motor_id == 1) {
        // 配置timer1
        timer_id = MCPWM_TIMER_1;
        mcpwm_gpio_init(MCPWM_UNIT_0, MCPWM1A, pin1);
        mcpwm_gpio_init(MCPWM_UNIT_0, MCPWM1B, pin2);
    }else{
        Serial.println("motor_id error");
    }

    mcpwm_config_t pwm_config;
    pwm_config.frequency = 5000;
    pwm_config.cmpr_a = 0;
    pwm_config.cmpr_b = 0;
    pwm_config.counter_mode = MCPWM_UP_COUNTER;
    pwm_config.duty_mode = MCPWM_DUTY_MODE_0;

    mcpwm_init(MCPWM_UNIT_0, timer_id, &pwm_config);
}

// 设置电机速度
void Motors::set_speed(int motor_id, int speed) {
    mcpwm_timer_t timer_id;
    // 设置电机速度
    if (motor_id == 0) {
        // 配置timer0
        timer_id = MCPWM_TIMER_0;
    } else if (motor_id == 1) {
        // 配置timer1
        timer_id = MCPWM_TIMER_1;
    }else{
        Serial.println("motor_id error");
    }
    // 限定速度设置 -30 30 之间，speed=0
    // 因为占空比小于30，电机动不了，还嗡嗡响
    // if(speed < 30 && speed > -30){
    //     speed = 0;
    // }


    if(speed > 0){ // 电机正转，小车向前移动
        //  A 引脚要输出PWM, B 引脚要输出0
        // 先将B引脚设置为低电平
        mcpwm_set_signal_low(MCPWM_UNIT_0,timer_id, MCPWM_OPR_B);
        // 设置A引脚PWM输出
        mcpwm_set_duty(MCPWM_UNIT_0, timer_id, MCPWM_OPR_A, speed);
        // 设置A引脚为占空比模式
        mcpwm_set_duty_type(MCPWM_UNIT_0, timer_id, MCPWM_OPR_A, MCPWM_DUTY_MODE_0);
    }else{
        // 电机反转，小车向后移动 
        // A 引脚要输出0, B 引脚要输出PWM
       // 先将B引脚设置为低电平
        mcpwm_set_signal_low(MCPWM_UNIT_0,timer_id, MCPWM_OPR_A);
        // 设置A引脚PWM输出
        mcpwm_set_duty(MCPWM_UNIT_0, timer_id, MCPWM_OPR_B, -speed);
        // 设置A引脚为占空比模式
        mcpwm_set_duty_type(MCPWM_UNIT_0, timer_id, MCPWM_OPR_B, MCPWM_DUTY_MODE_0);
    }
}
