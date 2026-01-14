/**
 * @file battery.c
 * @brief 电池电量检测实现文件
 * @details 实现智能小车的电池电量检测功能，包含电量模拟和更新逻辑
 * @author Trae AI
 * @date 2026-01-15
 */
#include "battery.h"

/**
 * @brief 电池电量全局变量
 * @details 存储当前电池电量百分比，范围0-100%
 * @note 初始值设为100%，实际应用中应通过ADC检测初始化
 */
unsigned char g_battery_level = 100; // 电池电量（0-100%）

/**
 * @brief 电池电量检测函数
 * @details 检测当前电池电量并更新g_battery_level变量
 * @return 无
 * @note 本实现为简化版本，使用模拟值模拟电池电量变化：
 *       1. 实际应用中应使用ADC采样BATTERY_ADC引脚电压
 *       2. 通过电压值计算实际电池电量百分比
 *       3. 本实现每调用100次，电量减少1%，到0%后重置为100%
 */
void Battery_Check()
{
    // 静态计数器，用于控制电量更新频率
    static unsigned char count = 0;
    
    count++;
    if (count >= 100)  // 每调用100次更新一次电量
    {
        count = 0;
        
        // 模拟电池电量变化
        if (g_battery_level > 0)
            g_battery_level--;  // 电量减少1%
        else
            g_battery_level = 100;  // 电量耗尽后重置为100%
    }
}