// 如果没有定义LED_H这个宏，主要作用是防止头文件被重复包含
#ifndef LED_H
// 那么就定义
#define LED_H 

// 定义内容
class Led{
    // public 修饰的内容外部可以直接访问
    public:
        // 构造函数，用于初始化对象
        Led(int pin);
        // 设置灯的状态
        void set_state(int state);
    // private 修饰的内容外部不能直接访问
    private:
        int pin;
        int state;
};



#endif