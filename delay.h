/**
 * @file delay.h
 * @brief 延时函数头文件
 * @details 提供毫秒级和微秒级延时函数，用于智能小车各模块的时序控制
 * @author Trae AI
 * @date 2026-01-15
 */
#ifndef DELAY_H
#define DELAY_H

#include "STC89C5xRC.H"

/**
 * @brief 毫秒级延时函数
 * @param ms 延时时间，单位为毫秒
 * @return 无
 */
void Delay(unsigned int ms);

/**
 * @brief 10微秒级延时函数
 * @param us 延时时间，单位为10微秒
 * @return 无
 */
void Delay10us(unsigned int us);

#endif