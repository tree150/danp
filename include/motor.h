#ifndef MOTOR_H
#define MOTOR_H

#include "STC89C5xRC.H"

// 电机驱动引脚定义
#define IN1 P10
#define IN2 P11
#define IN3 P12
#define IN4 P13
#define ENA P20
#define ENB P21

// 速度定义
#define MAX_SPEED 100
#define MIN_SPEED 30

// 方向定义
#define DIR_FORWARD 0      // 前进
#define DIR_BACKWARD 1     // 后退
#define DIR_LEFT 2         // 左转
#define DIR_RIGHT 3        // 右转
#define DIR_STOP 4         // 停止

// 函数声明
void Motor_Init();
void Motor_Forward();
void Motor_Backward();
void Motor_Left();
void Motor_Right();
void Motor_Stop();
void Set_Speed(unsigned char speed);

#endif