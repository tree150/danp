#include "STC89C5xRC.H"
#include "motor.h"
#include "ir_remote.h"
#include "lcd1602.h"
#include "infrared.h"
#include "track.h"
#include "battery.h"
#include "mode.h"

// 延时函数（1ms）
void Delay(unsigned int ms)
{
    unsigned int i, j;
    for (i = ms; i > 0; i--)
        for (j = 110; j > 0; j--);
}

// 全局变量声明（外部定义）
extern unsigned char g_current_mode; // 当前运行模式
extern unsigned char g_current_dir;     // 当前行驶方向
extern unsigned char g_speed_level;    // 速度等级（1-5）
extern unsigned char g_battery_level;  // 电池电量（0-100%）

// 主函数
void main()
{
    // 初始化各模块
    Motor_Init();
    IR_Init();
    LCD_Init();
    Mode_Indicator();
    
    // 设置初始速度
    Set_Speed(g_speed_level * 20);
    
    // LCD初始化显示
    LCD_UpdateStatus();
    
    while (1)
    {
        // 处理红外遥控指令
        IR_Decode();
        
        // 根据当前模式执行相应功能
        switch (g_current_mode)
        {
            case MODE_MANUAL:
                // 手动模式，由红外遥控直接控制
                break;
            case MODE_OBSTACLE:
                // 避障模式
                Avoid_Obstacle();
                break;
            case MODE_TRACK:
                // 循迹模式
                Track_Line();
                break;
        }
        
        // 检测电池电量
        Battery_Check();
        
        // 更新LCD显示
        LCD_UpdateStatus();
        
        // 延时，控制反应速度
        Delay(100);
    }
}