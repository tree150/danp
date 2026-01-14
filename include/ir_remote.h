#ifndef IR_REMOTE_H
#define IR_REMOTE_H

#include "STC89C5xRC.H"

// 红外遥控接收引脚定义
#define IR_RECEIVE P35

// 红外遥控按键定义
#define IR_KEY_FORWARD 0x01  // 前进
#define IR_KEY_BACKWARD 0x02 // 后退
#define IR_KEY_LEFT 0x03     // 左转
#define IR_KEY_RIGHT 0x04    // 右转
#define IR_KEY_STOP 0x05     // 停止
#define IR_KEY_MODE 0x06     // 模式切换
#define IR_KEY_SPEED_UP 0x07 // 加速
#define IR_KEY_SPEED_DOWN 0x08 // 减速

// 模式定义
#define MODE_MANUAL 0      // 手动模式
#define MODE_OBSTACLE 1    // 避障模式
#define MODE_TRACK 2       // 循迹模式

// 全局变量声明（外部使用）
extern unsigned char g_current_mode; // 当前运行模式
extern unsigned char g_current_dir;     // 当前行驶方向
extern unsigned char g_speed_level;    // 速度等级（1-5）

// 函数声明
void IR_Init();
void IR_Decode();

#endif