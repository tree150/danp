#include "motor.h"
#include "delay.h"
#include <intrins.h>

// 电机初始化
void Motor_Init()
{
    // 初始化电机驱动引脚为输出
    P1 = 0x00;
    ENA = 0;
    ENB = 0;
}

// 电机前进
void Motor_Forward()
{
    IN1 = 1;
    IN2 = 0;
    IN3 = 1;
    IN4 = 0;
}

// 电机后退
void Motor_Backward()
{
    IN1 = 0;
    IN2 = 1;
    IN3 = 0;
    IN4 = 1;
}

// 电机左转
void Motor_Left()
{
    IN1 = 0;
    IN2 = 1;
    IN3 = 1;
    IN4 = 0;
}

// 电机右转
void Motor_Right()
{
    IN1 = 1;
    IN2 = 0;
    IN3 = 0;
    IN4 = 1;
}

// 电机停止
void Motor_Stop()
{
    IN1 = 0;
    IN2 = 0;
    IN3 = 0;
    IN4 = 0;
}

// PWM速度控制（简化版）
void Set_Speed(unsigned char speed)
{
    // 这里使用简化的速度控制，实际应用中建议使用定时器中断实现PWM
    ENA = (speed > 50) ? 1 : 0;
    ENB = (speed > 50) ? 1 : 0;
}