/**
 * @file ir_remote.h
 * @brief 红外遥控功能头文件
 * @details 定义红外遥控接收引脚、按键码、模式码和相关函数，实现智能小车的红外遥控功能
 * @author Trae AI
 * @date 2026-01-15
 */
#ifndef IR_REMOTE_H
#define IR_REMOTE_H

#include "STC89C5xRC.H"

/**
 * @brief 红外遥控接收引脚定义
 * @details 使用P3.5引脚作为红外遥控信号的输入引脚
 */
#define IR_RECEIVE   P35  // 红外遥控接收引脚

/**
 * @brief 红外遥控按键码定义
 * @details 定义红外遥控器各按键对应的命令码
 */
#define IR_KEY_FORWARD    0x01  // 前进按键
#define IR_KEY_BACKWARD   0x02  // 后退按键
#define IR_KEY_LEFT       0x03  // 左转按键
#define IR_KEY_RIGHT      0x04  // 右转按键
#define IR_KEY_STOP       0x05  // 停止按键
#define IR_KEY_MODE       0x06  // 模式切换按键
#define IR_KEY_SPEED_UP   0x07  // 加速按键
#define IR_KEY_SPEED_DOWN 0x08  // 减速按键

/**
 * @brief 运行模式定义
 * @details 定义智能小车的三种运行模式
 */
#define MODE_MANUAL       0   // 手动模式：通过红外遥控器控制
#define MODE_OBSTACLE     1   // 避障模式：自动检测并躲避障碍物
#define MODE_TRACK        2   // 循迹模式：自动跟随黑线行驶

/**
 * @brief 当前运行模式全局变量
 * @details 存储智能小车当前的运行模式
 */
extern unsigned char g_current_mode; // 当前运行模式

/**
 * @brief 当前行驶方向全局变量
 * @details 存储智能小车当前的行驶方向
 */
extern unsigned char g_current_dir;     // 当前行驶方向

/**
 * @brief 速度等级全局变量
 * @details 存储智能小车当前的速度等级（1-5级）
 */
extern unsigned char g_speed_level;    // 速度等级（1-5）

/**
 * @brief 红外遥控初始化函数
 * @details 初始化外部中断0用于红外信号接收，初始化定时器1用于计时
 * @return 无
 */
void IR_Init();

/**
 * @brief 红外遥控解码处理函数
 * @details 检查解码完成标志，验证数据正确性，并调用命令处理函数
 * @return 无
 */
void IR_Decode();

#endif