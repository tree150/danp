/**
 * @file lcd1602.h
 * @brief LCD1602显示功能头文件
 * @details 定义LCD1602的引脚、命令和相关函数，实现智能小车的LCD显示功能
 * @author Trae AI
 * @date 2026-01-15
 */
#ifndef LCD1602_H
#define LCD1602_H

#include "STC89C5xRC.H"

/**
 * @brief LCD1602引脚定义
 * @details 使用P0口作为数据口，P2口的部分引脚作为控制口
 */
#define LCD_DATA   P0    // LCD1602数据端口
#define LCD_RS     P22   // 寄存器选择引脚（0=命令，1=数据）
#define LCD_RW     P23   // 读写控制引脚（0=写，1=读）
#define LCD_EN     P24   // 使能引脚（高电平有效）

/**
 * @brief LCD1602初始化函数
 * @details 初始化LCD1602的工作模式和显示参数
 * @return 无
 */
void LCD_Init();

/**
 * @brief LCD1602写命令函数
 * @details 向LCD1602写入控制命令
 * @param cmd 要写入的命令码
 * @return 无
 */
void LCD_WriteCmd(unsigned char cmd);

/**
 * @brief LCD1602写数据函数
 * @details 向LCD1602写入显示数据
 * @param dat 要写入的数据
 * @return 无
 */
void LCD_WriteData(unsigned char dat);

/**
 * @brief LCD1602设置光标位置函数
 * @details 设置LCD1602的光标显示位置
 * @param x 列坐标（0-15）
 * @param y 行坐标（0-1）
 * @return 无
 */
void LCD_SetCursor(unsigned char x, unsigned char y);

/**
 * @brief LCD1602写字符串函数
 * @details 在指定位置写入ASCII字符串
 * @param x 列坐标（0-15）
 * @param y 行坐标（0-1）
 * @param str 要写入的字符串指针
 * @return 无
 */
void LCD_WriteString(unsigned char x, unsigned char y, unsigned char *str);

/**
 * @brief LCD1602写中文字符函数
 * @details 在指定位置写入16x16点阵的中文字符
 * @param x 列坐标（0-15）
 * @param y 行坐标（0-1）
 * @param index 中文字符在字库中的索引
 * @return 无
 */
void LCD_WriteChinese(unsigned char x, unsigned char y, unsigned char index);

/**
 * @brief LCD1602更新状态显示函数
 * @details 根据当前系统状态更新LCD1602的显示内容
 * @return 无
 */
void LCD_UpdateStatus();

#endif