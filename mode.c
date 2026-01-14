/**
 * @file mode.c
 * @brief 模式切换功能实现文件
 * @details 实现智能小车的运行模式切换和模式指示灯控制
 * @author Trae AI
 * @date 2026-01-15
 */
#include "mode.h"

/**
 * @brief 当前运行模式全局变量
 * @details 外部声明，实际定义在其他模块中
 */
extern unsigned char g_current_mode; // 当前运行模式

/**
 * @brief 模式切换函数
 * @details 在三种运行模式（手动→避障→循迹）之间循环切换
 * @return 无
 * @note 每次调用该函数，模式自动切换到下一种，循环往复
 */
void Mode_Switch()
{
    g_current_mode++;  // 切换到下一种模式
    
    // 如果超过最大模式值，重置为手动模式
    if (g_current_mode > MODE_TRACK)
    {
        g_current_mode = MODE_MANUAL;
    }
    
    Mode_Indicator();  // 更新模式指示灯
}

/**
 * @brief 模式指示灯控制函数
 * @details 根据当前运行模式控制相应的模式指示灯点亮
 * @return 无
 * @note 每个模式对应一个指示灯，点亮表示当前处于该模式
 */
void Mode_Indicator()
{
    // 先关闭所有模式指示灯
    MODE_LED1 = 0;  // 手动模式指示灯关闭
    MODE_LED2 = 0;  // 避障模式指示灯关闭
    MODE_LED3 = 0;  // 循迹模式指示灯关闭
    
    // 根据当前模式点亮对应指示灯
    switch (g_current_mode)
    {
        case MODE_MANUAL:    // 手动模式
            MODE_LED1 = 1;  // 点亮手动模式指示灯
            break;
        case MODE_OBSTACLE:  // 避障模式
            MODE_LED2 = 1;  // 点亮避障模式指示灯
            break;
        case MODE_TRACK:     // 循迹模式
            MODE_LED3 = 1;  // 点亮循迹模式指示灯
            break;
    }
}