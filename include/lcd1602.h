#ifndef LCD1602_H
#define LCD1602_H

#include "STC89C5xRC.H"

// LCD1602引脚定义
#define LCD_DATA P0
#define LCD_RS P22
#define LCD_RW P23
#define LCD_EN P24

// 函数声明
void LCD_Init();
void LCD_WriteCmd(unsigned char cmd);
void LCD_WriteData(unsigned char dat);
void LCD_SetCursor(unsigned char x, unsigned char y);
void LCD_WriteString(unsigned char x, unsigned char y, unsigned char *str);
void LCD_WriteChinese(unsigned char x, unsigned char y, unsigned char index);
void LCD_UpdateStatus();

#endif