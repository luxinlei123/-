#include "PidController.h"

PidController::PidController(){
    _kp = 0;
    _ki = 0;
    _kd = 0;
    _accumulated_error = 0;
    _last_error = 0;
}

void PidController::update_params(float kp, float ki, float kd){
    _kp = kp;
    _ki = ki;
    _kd = kd;
}

void  PidController::set_target(float target){
    _target = target;

}

float PidController::update(float current){
    // 计算误差
    float error = _target - current;
    // 计算累计误差
    _accumulated_error += error;
    // 限定累计无法范围
    if(_accumulated_error > 2500){
        _accumulated_error = 2500;
    }else if(_accumulated_error < -2500){
        _accumulated_error = -2500;
    }

    // 计算误差变化率
    float error_diff = error - _last_error;
    // 计算输出
    float output = _kp * error + _ki * _accumulated_error + _kd * error_diff;
    // 更新上一次误差
    _last_error = error;

    // 限定输出范围
    if(output > 100){
        output = 100;
    }else if(output < -100){
        output = -100;
    }

    return output;
}