#ifndef BATTERY_H
#define BATTERY_H

#include "STC89C5xRC.H"

// 电池电量检测引脚定义
#define BATTERY_ADC P14

// 全局变量声明（外部使用）
extern unsigned char g_battery_level; // 电池电量（0-100%）

// 函数声明
void Battery_Check();

#endif