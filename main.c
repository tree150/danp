/**
 * @file main.c
 * @brief 智能小车主程序
 * @details 本程序是基于STC89C52RC芯片的智能小车主控制程序，整合了红外遥控、电机控制、
 *          LCD显示、避障、循迹等功能模块，实现了多种运行模式的切换和控制。
 * @author Trae AI
 * @date 2026-01-15
 */

#include "STC89C5xRC.H"   // STC89C52RC芯片头文件
#include "delay.h"        // 延时函数头文件
#include "motor.h"        // 电机控制头文件
#include "ir_remote.h"    // 红外遥控头文件
#include "lcd1602.h"      // LCD1602显示头文件
#include "infrared.h"     // 红外避障头文件
#include "track.h"        // 循迹功能头文件
#include "battery.h"      // 电池检测头文件
#include "mode.h"         // 模式切换头文件

/**
 * @brief 全局变量声明（外部定义）
 */
extern unsigned char g_current_mode; // 当前运行模式（手动/避障/循迹）
extern unsigned char g_current_dir;  // 当前行驶方向
extern unsigned char g_speed_level;  // 当前速度等级（1-5级）
extern unsigned char g_battery_level; // 当前电池电量（0-100%）

/**
 * @brief 主函数
 * @details 程序入口函数，负责初始化各个功能模块，并进入主循环处理各种任务
 * @param 无
 * @return 无
 */
void main()
{
    // 初始化各功能模块
    Motor_Init();      // 电机驱动模块初始化
    IR_Init();         // 红外遥控模块初始化
    LCD_Init();        // LCD1602显示模块初始化
    Mode_Indicator();  // 模式指示灯初始化
    
    // 设置初始速度（速度等级×20）
    Set_Speed(g_speed_level * 20);
    
    // LCD初始化显示，显示当前状态
    LCD_UpdateStatus();
    
    // 主循环，持续处理各种任务
    while (1)
    {
        // 处理红外遥控指令，解析遥控器按键
        IR_Decode();
        
        // 根据当前模式执行相应功能
        switch (g_current_mode)
        {
            case MODE_MANUAL:      // 手动模式
                // 手动模式下，由红外遥控直接控制小车运动
                // 命令处理已在IR_Decode()中完成
                break;
            case MODE_OBSTACLE:    // 避障模式
                // 自动避障模式，通过红外传感器检测障碍物并自动躲避
                Avoid_Obstacle();
                break;
            case MODE_TRACK:       // 循迹模式
                // 自动循迹模式，通过红外传感器检测黑线并自动跟随
                Track_Line();
                break;
        }
        
        // 检测电池电量，更新g_battery_level变量
        Battery_Check();
        
        // 更新LCD显示，显示当前模式、方向、速度和电量
        LCD_UpdateStatus();
        
        // 延时100ms，控制系统反应速度，避免CPU资源过度占用
        Delay(100);
    }
}