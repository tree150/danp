/**
 * @file track.c
 * @brief 红外循迹功能实现文件
 * @details 实现智能小车的红外循迹检测和自动循迹逻辑，根据传感器检测结果控制小车跟随黑线行驶
 * @author Trae AI
 * @date 2026-01-15
 */
#include "track.h"
#include "motor.h"
#include "delay.h"  // 使用统一的延时模块

/**
 * @brief 红外循迹检测函数
 * @return 8位无符号整数，表示两个红外循迹传感器的检测结果
 *         bit0: 左传感器(0=检测到黑线, 1=未检测到黑线)
 *         bit1: 右传感器(0=检测到黑线, 1=未检测到黑线)
 * @note 传感器输出为低电平有效，检测到黑线时输出0
 */
unsigned char Track_Detect()
{
    unsigned char result = 0;
    
    // 读取循迹传感器数据，左右两个传感器分别对应bit0、bit1
    if (TRACK_LEFT == 0)    // 左侧传感器检测到黑线
        result |= 0x01;
    if (TRACK_RIGHT == 0)   // 右侧传感器检测到黑线
        result |= 0x02;
    
    return result;
}

/**
 * @brief 自动循迹功能实现函数
 * @details 根据红外循迹传感器检测结果，控制小车自动跟随黑线行驶
 * @return 无
 * @note 循迹策略：
 *       1. 都检测到黑线：前进
 *       2. 左传感器检测到黑线：左转
 *       3. 右传感器检测到黑线：右转
 *       4. 都没检测到黑线：停止并调整方向
 */
void Track_Line()
{
    unsigned char track_data = Track_Detect();  // 获取循迹传感器检测结果
    
    // 根据不同的检测结果，执行不同的循迹策略
    switch (track_data)
    {
        case 0x00:  // 都没检测到黑线，停止并调整方向
            Motor_Stop();
            Delay(100);  // 停止100ms
            Motor_Left();
            Delay(200);  // 左转200ms寻找黑线
            break;
        
        case 0x01:  // 左传感器检测到黑线，左转
            Motor_Left();
            break;
        
        case 0x02:  // 右传感器检测到黑线，右转
            Motor_Right();
            break;
        
        case 0x03:  // 都检测到黑线，正常前进
            Motor_Forward();
            break;
        
        default:    // 其他情况，默认前进
            Motor_Forward();
            break;
    }
}