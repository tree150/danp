#include <STC89C5xRC.H>
#include "LCD1602.h"
#include "Delay.h"
#include "Key.h"
#include "menu.h"
#include "PWM.h"
#include "Timer.h"
#include "UART.h"

// 硬件定义
sbit LED = P2^0;

void System_Init(void)
{
    // 初始化各端口初始状态
    P0 = 0x00;  // LCD数据口/控制口
    P1 = 0x00;  // PWM和LED
    P2 = 0xFF;  // LCD使能和LED/蜂鸣器选通
    P3 = 0xFF;  // 按键和串口
    
    // 系统初始化
    LCD_Init();
    PWM_Init();
    UART_Init();  // 串口初始化
    Key_Init();   // 按键初始化
    
    // 关闭所有设备
    LED = 1;
    PWM_SetDuty(0);
    
    // 初始化定时器
    Timer0_Init();
    
    // 初始化时显示状态信息
    LCD_ShowString(1, 1, "System Initializing");
    LCD_ShowString(2, 1, "Please wait...    ");
    
    Delay(100);
}

void main()
{
    // 系统初始化
    System_Init();
    
    while(1)
    {
        // 清除初始化信息
        LCD_ShowString(1, 1, "                ");
        LCD_ShowString(2, 1, "                ");
        Delay(50);
        
        // 调用主菜单
        MainMenu();
    }
}