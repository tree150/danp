#include "battery.h"

// 全局变量定义
unsigned char g_battery_level = 100; // 电池电量（0-100%）

// 电池电量检测
void Battery_Check()
{
    // 简化的电池电量检测，实际应用中应使用ADC
    // 这里使用模拟值，实际应通过ADC读取P1.4引脚电压
    static unsigned char count = 0;
    count++;
    if (count >= 100)
    {
        count = 0;
        // 模拟电池电量变化
        if (g_battery_level > 0)
            g_battery_level--;
        else
            g_battery_level = 100;
    }
}