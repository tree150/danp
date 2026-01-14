#include "ir_remote.h"
#include "motor.h"
#include "mode.h"
#include "delay.h"
#include <intrins.h>

// 红外遥控相关变量
unsigned char g_ir_code[4]; // 红外解码数据（地址码、地址反码、命令码、命令反码）
unsigned char g_ir_flag = 0; // 红外解码完成标志
unsigned char g_ir_bit_count = 0; // 红外接收位数计数
unsigned int g_ir_timer = 0; // 红外解码定时器

// 全局变量定义
unsigned char g_current_mode = MODE_MANUAL; // 当前运行模式
unsigned char g_current_dir = DIR_STOP;     // 当前行驶方向
unsigned char g_speed_level = 3;            // 速度等级（1-5）

// 红外遥控初始化
void IR_Init()
{
    // 初始化外部中断0
    IT0 = 1; // 下降沿触发
    EX0 = 1; // 使能外部中断0
    EA = 1;  // 全局中断使能
    
    // 初始化定时器1（用于红外解码）
    TMOD |= 0x10; // 定时器1工作在方式1
    TH1 = 0x00;
    TL1 = 0x00;
    ET1 = 1; // 使能定时器1中断
    TR1 = 1; // 启动定时器1
}

// 红外接收外部中断服务程序
void IR_Receive_ISR() interrupt 0
{
    // 红外接收中断处理
    unsigned int time = TH1 * 256 + TL1;
    TH1 = 0;
    TL1 = 0;
    
    if (time >= 13500 && time <= 14500) // 引导码（9ms低电平+4.5ms高电平）
    {
        g_ir_bit_count = 0;
        g_ir_flag = 0;
    }
    else if (time >= 1100 && time <= 1900) // 逻辑0（560us低电平+560us高电平）
    {
        g_ir_code[g_ir_bit_count / 8] &= ~(0x01 << (g_ir_bit_count % 8));
        g_ir_bit_count++;
    }
    else if (time >= 2200 && time <= 3000) // 逻辑1（560us低电平+1.69ms高电平）
    {
        g_ir_code[g_ir_bit_count / 8] |= (0x01 << (g_ir_bit_count % 8));
        g_ir_bit_count++;
    }
    
    if (g_ir_bit_count >= 32) // 接收完32位数据
    {
        g_ir_bit_count = 0;
        g_ir_flag = 1; // 设置解码完成标志
    }
}

// 定时器1中断服务程序（用于红外解码计时）
void Timer1_ISR() interrupt 3
{
    TH1 = 0;
    TL1 = 0;
    g_ir_timer++;
    
    if (g_ir_timer > 1000) // 超过10ms无信号，重置接收状态
    {
        g_ir_bit_count = 0;
        g_ir_flag = 0;
    }
}

// 红外遥控命令处理
void IR_Process()
{
    unsigned char cmd = g_ir_code[2];
    
    switch (cmd)
    {
        case IR_KEY_FORWARD:
            g_current_dir = DIR_FORWARD;
            Motor_Forward();
            break;
        case IR_KEY_BACKWARD:
            g_current_dir = DIR_BACKWARD;
            Motor_Backward();
            break;
        case IR_KEY_LEFT:
            g_current_dir = DIR_LEFT;
            Motor_Left();
            break;
        case IR_KEY_RIGHT:
            g_current_dir = DIR_RIGHT;
            Motor_Right();
            break;
        case IR_KEY_STOP:
            g_current_dir = DIR_STOP;
            Motor_Stop();
            break;
        case IR_KEY_MODE:
            Mode_Switch();
            break;
        case IR_KEY_SPEED_UP:
            if (g_speed_level < 5) g_speed_level++;
            Set_Speed(g_speed_level * 20);
            break;
        case IR_KEY_SPEED_DOWN:
            if (g_speed_level > 1) g_speed_level--;
            Set_Speed(g_speed_level * 20);
            break;
        default:
            break;
    }
}

// 红外遥控解码处理
void IR_Decode()
{
    if (g_ir_flag)
    {
        // 验证地址码和命令码
        if ((g_ir_code[0] == ~g_ir_code[1]) && (g_ir_code[2] == ~g_ir_code[3]))
        {
            // 解码成功，处理命令
            IR_Process();
        }
        g_ir_flag = 0;
    }
}