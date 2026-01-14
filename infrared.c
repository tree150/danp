/**
 * @file infrared.c
 * @brief 红外避障功能实现文件
 * @details 实现智能小车的红外避障检测和自动避障逻辑，根据传感器检测结果控制小车运动
 * @author Trae AI
 * @date 2026-01-15
 */
#include "infrared.h"
#include "motor.h"
#include "delay.h"  // 使用统一的延时模块

/**
 * @brief 红外避障检测函数
 * @return 8位无符号整数，表示三个红外传感器的检测结果
 *         bit0: 左传感器(0=有障碍物, 1=无障碍物)
 *         bit1: 中传感器(0=有障碍物, 1=无障碍物)
 *         bit2: 右传感器(0=有障碍物, 1=无障碍物)
 * @note 传感器输出为低电平有效，检测到障碍物时输出0
 */
unsigned char Infrared_Detect()
{
    unsigned char result = 0;
    
    // 读取红外避障传感器数据，左中右三个传感器分别对应bit0、bit1、bit2
    if (IR_LEFT == 0)     // 左侧传感器检测到障碍物
        result |= 0x01;
    if (IR_MIDDLE == 0)   // 中间传感器检测到障碍物
        result |= 0x02;
    if (IR_RIGHT == 0)    // 右侧传感器检测到障碍物
        result |= 0x04;
    
    return result;
}

/**
 * @brief 自动避障功能实现函数
 * @details 根据红外传感器检测结果，控制小车自动躲避障碍物
 * @return 无
 * @note 避障策略：
 *       1. 无障碍物：前进
 *       2. 单侧有障碍物：向相反方向转向
 *       3. 中间有障碍物：后退并转向
 *       4. 多侧有障碍物：后退并根据情况转向
 */
void Avoid_Obstacle()
{
    unsigned char ir_data = Infrared_Detect();  // 获取红外传感器检测结果
    
    // 根据不同的障碍物情况，执行不同的避障策略
    switch (ir_data)
    {
        case 0x00:  // 无障碍物，正常前进
            Motor_Forward();
            break;
        
        case 0x01:  // 仅左侧有障碍物，右转避开
            Motor_Right();
            Delay(500);  // 转向持续500ms
            break;
        
        case 0x02:  // 仅中间有障碍物，后退并左转
            Motor_Backward();
            Delay(500);  // 后退持续500ms
            Motor_Left();
            Delay(500);  // 左转持续500ms
            break;
        
        case 0x04:  // 仅右侧有障碍物，左转避开
            Motor_Left();
            Delay(500);  // 转向持续500ms
            break;
        
        case 0x03:  // 左中都有障碍物，后退并右转
            Motor_Backward();
            Delay(500);  // 后退持续500ms
            Motor_Right();
            Delay(500);  // 右转持续500ms
            break;
        
        case 0x05:  // 左右都有障碍物，后退并左转
            Motor_Backward();
            Delay(500);  // 后退持续500ms
            Motor_Left();
            Delay(500);  // 左转持续500ms
            break;
        
        case 0x06:  // 右中都有障碍物，后退并左转
            Motor_Backward();
            Delay(500);  // 后退持续500ms
            Motor_Left();
            Delay(500);  // 左转持续500ms
            break;
        
        case 0x07:  // 三个方向都有障碍物，持续后退
            Motor_Backward();
            Delay(1000);  // 后退持续1000ms
            break;
        
        default:    // 其他情况，默认前进
            Motor_Forward();
            break;
    }
}