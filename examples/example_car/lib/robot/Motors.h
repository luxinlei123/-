#ifndef MOTORS_H
#define MOTORS_H

// 创建电机类
class Motors{
    public:
        Motors();
        void add_motor(int motor_id, int pin1, int pin2);
        void set_speed(int motor_id, int speed);
    
        
};
#endif
