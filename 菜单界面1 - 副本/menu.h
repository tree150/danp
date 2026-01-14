#ifndef __MENU_H__
#define __MENU_H__

// 包含必要的头文件
#include <STC89C5xRC.H>

// 菜单功能声明
void MainMenu(void);
void LED_Func(void);
void UART_Func(void);
void Timer_Func(void);

// LED功能子函数
void LED_Switch(void);
void PWM_Control(void);

// 串口功能子函数
void UART_SendMenu(void);
void UART_ReceiveMenu(void);

// 定时器功能子函数
void Timer_Counter(void);
void Clock_System(void);

// 全局变量声明
extern unsigned char current_selection;

#endif