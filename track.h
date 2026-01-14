/**
 * @file track.h
 * @brief 红外循迹功能头文件
 * @details 定义红外循迹传感器引脚和循迹相关函数，实现智能小车的自动循迹功能
 * @author Trae AI
 * @date 2026-01-15
 */
#ifndef TRACK_H
#define TRACK_H

#include "STC89C5xRC.H"

/**
 * @brief 红外循迹传感器引脚定义
 * @details 使用P3口的P33和P34作为红外循迹传感器的输入引脚
 */
#define TRACK_LEFT   P33  // 左侧红外循迹传感器，0表示检测到黑线
#define TRACK_RIGHT  P34  // 右侧红外循迹传感器，0表示检测到黑线

/**
 * @brief 红外循迹检测函数
 * @return 8位无符号整数，表示两个红外循迹传感器的检测结果
 *         bit0: 左传感器(0=检测到黑线, 1=未检测到黑线)
 *         bit1: 右传感器(0=检测到黑线, 1=未检测到黑线)
 *         示例: 0x03表示左右传感器都检测到黑线
 */
unsigned char Track_Detect();

/**
 * @brief 自动循迹功能实现函数
 * @details 根据红外循迹传感器检测结果，控制小车自动跟随黑线行驶
 * @return 无
 */
void Track_Line();

#endif