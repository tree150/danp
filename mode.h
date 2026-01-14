/**
 * @file mode.h
 * @brief 模式切换功能头文件
 * @details 定义智能小车的运行模式、模式指示灯引脚和模式切换相关函数
 * @author Trae AI
 * @date 2026-01-15
 */
#ifndef MODE_H
#define MODE_H

#include "STC89C5xRC.H"

/**
 * @brief 模式指示灯引脚定义
 * @details 使用P1口的高3位作为模式指示灯的输出引脚
 */
#define MODE_LED1   P15  // 手动模式指示灯，1表示点亮
#define MODE_LED2   P16  // 避障模式指示灯，1表示点亮
#define MODE_LED3   P17  // 循迹模式指示灯，1表示点亮

/**
 * @brief 运行模式定义
 * @details 定义智能小车的三种运行模式
 */
#define MODE_MANUAL    0   // 手动模式：通过红外遥控器控制
#define MODE_OBSTACLE  1   // 避障模式：自动检测并躲避障碍物
#define MODE_TRACK     2   // 循迹模式：自动跟随黑线行驶

/**
 * @brief 当前运行模式全局变量
 * @details 存储智能小车当前的运行模式
 */
extern unsigned char g_current_mode; // 当前运行模式

/**
 * @brief 模式切换函数
 * @details 在三种运行模式之间循环切换
 * @return 无
 */
void Mode_Switch();

/**
 * @brief 模式指示灯控制函数
 * @details 根据当前运行模式控制相应的模式指示灯点亮
 * @return 无
 */
void Mode_Indicator();

#endif