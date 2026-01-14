/**
 * @file infrared.h
 * @brief 红外避障功能头文件
 * @details 定义红外避障传感器引脚和避障相关函数，实现智能小车的自动避障功能
 * @author Trae AI
 * @date 2026-01-15
 */
#ifndef INFRARED_H
#define INFRARED_H

#include "STC89C5xRC.H"

/**
 * @brief 红外避障传感器引脚定义
 * @details 使用P3口的低3位作为红外避障传感器的输入引脚
 */
#define IR_LEFT     P30  // 左侧红外避障传感器，0表示检测到障碍物
#define IR_MIDDLE   P31  // 中间红外避障传感器，0表示检测到障碍物
#define IR_RIGHT    P32  // 右侧红外避障传感器，0表示检测到障碍物

/**
 * @brief 红外避障检测函数
 * @return 8位无符号整数，表示三个红外传感器的检测结果
 *         bit0: 左传感器(0=有障碍物, 1=无障碍物)
 *         bit1: 中传感器(0=有障碍物, 1=无障碍物)
 *         bit2: 右传感器(0=有障碍物, 1=无障碍物)
 *         示例: 0x03表示左中和传感器都检测到障碍物
 */
unsigned char Infrared_Detect();

/**
 * @brief 自动避障功能实现函数
 * @details 根据红外传感器检测结果，控制小车自动躲避障碍物
 * @return 无
 */
void Avoid_Obstacle();

#endif