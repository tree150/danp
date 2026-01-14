#include "track.h"
#include "motor.h"

// 延时函数（1ms）
void Delay(unsigned int ms)
{
    unsigned int i, j;
    for (i = ms; i > 0; i--)
        for (j = 110; j > 0; j--);
}

// 红外循迹检测
unsigned char Track_Detect()
{
    unsigned char result = 0;
    // 读取循迹传感器数据
    // 左右两个传感器，分别对应bit0、bit1
    if (TRACK_LEFT == 0) result |= 0x01;   // 左传感器检测到黑线
    if (TRACK_RIGHT == 0) result |= 0x02;  // 右传感器检测到黑线
    return result;
}

// 循迹功能实现
void Track_Line()
{
    unsigned char track_data = Track_Detect();
    
    switch (track_data)
    {
        case 0x00:  // 都没检测到黑线，停止或调整方向
            Motor_Stop();
            Delay(100);
            Motor_Left();
            Delay(200);
            break;
        case 0x01:  // 左传感器检测到黑线，左转
            Motor_Left();
            break;
        case 0x02:  // 右传感器检测到黑线，右转
            Motor_Right();
            break;
        case 0x03:  // 都检测到黑线，前进
            Motor_Forward();
            break;
        default:
            Motor_Forward();
            break;
    }
}