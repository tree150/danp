#include "mode.h"

// 全局变量定义（外部声明）
extern unsigned char g_current_mode; // 当前运行模式

// 模式切换
void Mode_Switch()
{
    g_current_mode++;
    if (g_current_mode > MODE_TRACK)
    {
        g_current_mode = MODE_MANUAL;
    }
    Mode_Indicator();
}

// 模式指示灯
void Mode_Indicator()
{
    // 模式指示灯控制
    MODE_LED1 = 0;
    MODE_LED2 = 0;
    MODE_LED3 = 0;
    
    switch (g_current_mode)
    {
        case MODE_MANUAL:
            MODE_LED1 = 1;
            break;
        case MODE_OBSTACLE:
            MODE_LED2 = 1;
            break;
        case MODE_TRACK:
            MODE_LED3 = 1;
            break;
    }
}