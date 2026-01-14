/**
 * @file battery.h
 * @brief 电池电量检测头文件
 * @details 定义电池电量检测相关引脚、变量和函数，实现智能小车电池电量的检测和管理
 * @author Trae AI
 * @date 2026-01-15
 */
#ifndef BATTERY_H
#define BATTERY_H

#include "STC89C5xRC.H"

/**
 * @brief 电池电量检测引脚定义
 * @details 使用P1.4引脚作为电池电压检测输入，实际应用中应连接ADC电路
 */
#define BATTERY_ADC   P14  // 电池电量检测引脚，用于ADC采样

/**
 * @brief 电池电量全局变量
 * @details 存储当前电池电量百分比，范围0-100%
 */
extern unsigned char g_battery_level; // 电池电量（0-100%）

/**
 * @brief 电池电量检测函数
 * @details 检测当前电池电量并更新g_battery_level变量
 * @return 无
 */
void Battery_Check();

#endif