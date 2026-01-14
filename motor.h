/**
 * @file motor.h
 * @brief 电机驱动功能头文件
 * @details 定义电机驱动引脚、速度和方向常量，以及电机控制相关函数
 * @author Trae AI
 * @date 2026-01-15
 */
#ifndef MOTOR_H
#define MOTOR_H

#include "STC89C5xRC.H"

/**
 * @brief 电机驱动引脚定义
 * @details 使用P1口低4位作为电机方向控制引脚，P2口低2位作为电机使能引脚
 */
#define IN1     P10  // 左电机方向控制引脚1
#define IN2     P11  // 左电机方向控制引脚2
#define IN3     P12  // 右电机方向控制引脚1
#define IN4     P13  // 右电机方向控制引脚2
#define ENA     P20  // 左电机使能引脚
#define ENB     P21  // 右电机使能引脚

/**
 * @brief 速度常量定义
 * @details 定义电机速度的最大值和最小值
 */
#define MAX_SPEED 100  // 最大速度值
#define MIN_SPEED 30   // 最小速度值

/**
 * @brief 方向常量定义
 * @details 定义小车的五种行驶方向
 */
#define DIR_FORWARD   0   // 前进
#define DIR_BACKWARD  1   // 后退
#define DIR_LEFT      2   // 左转
#define DIR_RIGHT     3   // 右转
#define DIR_STOP      4   // 停止

/**
 * @brief 电机驱动初始化函数
 * @details 初始化电机驱动引脚为输出模式，并将所有引脚置低
 * @return 无
 */
void Motor_Init();

/**
 * @brief 电机前进函数
 * @details 控制电机正转，使小车向前行驶
 * @return 无
 */
void Motor_Forward();

/**
 * @brief 电机后退函数
 * @details 控制电机反转，使小车向后行驶
 * @return 无
 */
void Motor_Backward();

/**
 * @brief 电机左转函数
 * @details 控制左右电机差速转动，使小车向左转弯
 * @return 无
 */
void Motor_Left();

/**
 * @brief 电机右转函数
 * @details 控制左右电机差速转动，使小车向右转弯
 * @return 无
 */
void Motor_Right();

/**
 * @brief 电机停止函数
 * @details 停止所有电机转动
 * @return 无
 */
void Motor_Stop();

/**
 * @brief 速度设置函数
 * @details 简化版速度控制，通过控制电机使能引脚的高低电平实现
 * @param speed 速度值（0-100）
 * @return 无
 */
void Set_Speed(unsigned char speed);

#endif