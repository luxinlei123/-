#include <Arduino.h>
/**
如何快速掌握C语言：
1. 如何定义变量：
     变量类型 变量名 = 值;
     int a = 10;
     float b = 3.14;
     char c = 'a';
2. 如何使用if else：
     if (条件) {
        // 代码块1
     }else if(条件){
        // 代码块3
     }else {
        // 代码块2
     }
3. 如何使用for循环：
     for (int i=0; i<10; i++) {
        // 代码块
        Serial.println(i);
     }
4. 如何使用while循环：
     while (i<10) {
        // 代码块
        Serial.println(i);
        i++;
     }
5. 如何定义函数：
     函数返回类型 函数名(参数列表) {
        // 代码块
        return 返回值;
     }
     无返回值函数
     void 函数名(参数类型 参数名, 参数类型 参数名2) {
        // 代码块
     }
     有返回值函数
     函数返回类型 函数名(参数类型 参数名, 参数类型 参数名2) {
        // 代码块
        return 返回值;
     }
     int add(int a,int b){
        return a+b;
     }

*/
// put function declarations here:
// 函数声明
//int myFunction(int x, int y);

// arduino框架要调用的函数
// 初始化函数，在程序开始时只调用一次
// 一般我们需要初始化设置的操作，就写在这个函数里面
void setup() {
  // put your setup code here, to run once:
  // 初始化串口
  Serial.begin(115200);
  // 打印初始化完成
  Serial.println("setup done");
}
/**
 * @brief 主循环函数，在程序运行时会不断调用
 * 这个函数会不停的被arduino框架调用
 需要重复执行的任务就放在这个函数里面
 */
void loop() {
  // put your main code here, to run repeatedly:
  // 串口输入
  // 判断当前串口缓冲区是否有数据可读
  if (Serial.available() > 0) { 
    // 读取字符串
    String input = Serial.readStringUntil('\n');
    // 打印串口输入
    Serial.println(input);
  }
  // 延时1秒
  //delay(1000);
  // 打印hello world
  //Serial.println("hello world");
}