#ifndef KINEMATICS_H
#define KINEMATICS_H

// 定义一个里程计的结构体
typedef struct{
    float x; // 机器人在x轴上的位置
    float y; // 机器人在y轴上的位置
    float theta; // 机器人的角度
    float v; // 机器人线速度
    float w; // 机器人角速度
} odom_t;

// 运动学计算
class Kinematics{
    public:
        // 构造函数
        Kinematics();
        
        // 运动学正解
        void forward(float v_left, float v_right, float& linear_vel, float& angular_vel);
        // 运动学逆解
        void inverse(float linear_vel, float angular_vel, float& v_left, float& v_right);

        // 更新机器人里程计信息
        void update_odom(float v_left, float v_right);
        odom_t _odom; // 机器人的里程计
    private:
        float _wheel_radius; // 轮子的半径
        float _wheel_distance;  // 两个轮子之间的距离
        



};



#endif 