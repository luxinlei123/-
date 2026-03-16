#ifndef PIDCONTROLLER_H
#define PIDCONTROLLER_H

class PidController{
public:
    PidController();
    void update_params(float kp, float ki, float kd);
    float update(float current);
    void set_target(float target);
private:        
    // 系数
    float _kp, _ki, _kd;
    // 累计误差
    float _accumulated_error;   
    // 上一次误差
    float _last_error;
    // 目标值
    float _target;
};



#endif