#include "motor.h"
#include "delay.h"
#include <intrins.h>

/**
 * @brief  电机驱动初始化函数
 * @details 初始化电机驱动引脚为输出模式，并将所有引脚置低
 * @param  无
 * @return 无
 */
void Motor_Init()
{
    P1 = 0x00;    // 将P1口全部置低
    ENA = 0;       // 左电机使能引脚置低（初始停止状态）
    ENB = 0;       // 右电机使能引脚置低（初始停止状态）
}

/**
 * @brief  电机前进函数
 * @details 控制电机正转，使小车向前行驶
 * @param  无
 * @return 无
 */
void Motor_Forward()
{
    IN1 = 1;       // 左电机正转控制
    IN2 = 0;       // 左电机正转控制
    IN3 = 1;       // 右电机正转控制
    IN4 = 0;       // 右电机正转控制
}

/**
 * @brief  电机后退函数
 * @details 控制电机反转，使小车向后行驶
 * @param  无
 * @return 无
 */
void Motor_Backward()
{
    IN1 = 0;       // 左电机反转控制
    IN2 = 1;       // 左电机反转控制
    IN3 = 0;       // 右电机反转控制
    IN4 = 1;       // 右电机反转控制
}

/**
 * @brief  电机左转函数
 * @details 控制左右电机差速转动，使小车向左转弯
 * @param  无
 * @return 无
 */
void Motor_Left()
{
    IN1 = 0;       // 左电机反转
    IN2 = 1;       // 左电机反转
    IN3 = 1;       // 右电机正转
    IN4 = 0;       // 右电机正转
}

/**
 * @brief  电机右转函数
 * @details 控制左右电机差速转动，使小车向右转弯
 * @param  无
 * @return 无
 */
void Motor_Right()
{
    IN1 = 1;       // 左电机正转
    IN2 = 0;       // 左电机正转
    IN3 = 0;       // 右电机反转
    IN4 = 1;       // 右电机反转
}

/**
 * @brief  电机停止函数
 * @details 停止所有电机转动
 * @param  无
 * @return 无
 */
void Motor_Stop()
{
    IN1 = 0;       // 左电机停止
    IN2 = 0;       // 左电机停止
    IN3 = 0;       // 右电机停止
    IN4 = 0;       // 右电机停止
}

/**
 * @brief  速度设置函数
 * @details 简化版速度控制，通过控制电机使能引脚的高低电平实现
 * @param  speed - 速度值（0-100）
 * @return 无
 * @note   实际应用中建议使用PWM实现精细化速度控制
 */
void Set_Speed(unsigned char speed)
{
    // 简化的速度控制：速度大于50时使能电机，否则停止
    ENA = (speed > 50) ? 1 : 0;   // 左电机使能控制
    ENB = (speed > 50) ? 1 : 0;   // 右电机使能控制
}