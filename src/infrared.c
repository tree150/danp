#include "infrared.h"
#include "motor.h"

// 延时函数（1ms）
void Delay(unsigned int ms)
{
    unsigned int i, j;
    for (i = ms; i > 0; i--)
        for (j = 110; j > 0; j--);
}

// 红外避障检测
unsigned char Infrared_Detect()
{
    unsigned char result = 0;
    // 读取红外避障传感器数据
    // 左中右三个传感器，分别对应bit0、bit1、bit2
    if (IR_LEFT == 0) result |= 0x01;   // 左传感器检测到障碍物
    if (IR_MIDDLE == 0) result |= 0x02; // 中传感器检测到障碍物
    if (IR_RIGHT == 0) result |= 0x04;  // 右传感器检测到障碍物
    return result;
}

// 避障功能实现
void Avoid_Obstacle()
{
    unsigned char ir_data = Infrared_Detect();
    
    switch (ir_data)
    {
        case 0x00:  // 无障碍物，前进
            Motor_Forward();
            break;
        case 0x01:  // 左侧有障碍物，右转
            Motor_Right();
            Delay(500);
            break;
        case 0x02:  // 中间有障碍物，后退并转向
            Motor_Backward();
            Delay(500);
            Motor_Left();
            Delay(500);
            break;
        case 0x04:  // 右侧有障碍物，左转
            Motor_Left();
            Delay(500);
            break;
        case 0x03:  // 左中都有障碍物，后退并右转
            Motor_Backward();
            Delay(500);
            Motor_Right();
            Delay(500);
            break;
        case 0x05:  // 左右都有障碍物，后退并转向
            Motor_Backward();
            Delay(500);
            Motor_Left();
            Delay(500);
            break;
        case 0x06:  // 右中有障碍物，后退并左转
            Motor_Backward();
            Delay(500);
            Motor_Left();
            Delay(500);
            break;
        case 0x07:  // 三个方向都有障碍物，后退
            Motor_Backward();
            Delay(1000);
            break;
        default:
            Motor_Forward();
            break;
    }
}