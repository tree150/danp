#ifndef MODE_H
#define MODE_H

#include "STC89C5xRC.H"

// 模式指示灯引脚定义
#define MODE_LED1 P15
#define MODE_LED2 P16
#define MODE_LED3 P17

// 模式定义
#define MODE_MANUAL 0      // 手动模式
#define MODE_OBSTACLE 1    // 避障模式
#define MODE_TRACK 2       // 循迹模式

// 全局变量声明（外部使用）
extern unsigned char g_current_mode; // 当前运行模式

// 函数声明
void Mode_Switch();
void Mode_Indicator();

#endif