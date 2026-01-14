#include "ir_remote.h"
#include "motor.h"
#include "mode.h"
#include "delay.h"
#include <intrins.h>

/**
 * @brief  红外遥控相关变量定义
 */
unsigned char g_ir_code[4];     // 红外解码数据缓冲区（4字节：地址码、地址反码、命令码、命令反码）
unsigned char g_ir_flag = 0;    // 红外解码完成标志（1：解码完成，0：未完成）
unsigned char g_ir_bit_count = 0; // 红外接收位数计数器
unsigned int g_ir_timer = 0;    // 红外解码定时器，用于超时检测

/**
 * @brief  全局变量定义
 */
unsigned char g_current_mode = MODE_MANUAL; // 当前运行模式（手动/避障/循迹）
unsigned char g_current_dir = DIR_STOP;     // 当前行驶方向
unsigned char g_speed_level = 3;            // 速度等级（1-5级）

/**
 * @brief  红外遥控初始化函数
 * @details 初始化外部中断0用于红外信号接收，初始化定时器1用于计时
 * @param  无
 * @return 无
 */
void IR_Init()
{
    IT0 = 1;       // 设置外部中断0为下降沿触发
    EX0 = 1;       // 使能外部中断0
    EA = 1;        // 全局中断使能
    
    TMOD |= 0x10;   // 定时器1工作在方式1（16位定时器）
    TH1 = 0x00;     // 定时器1初始值设为0
    TL1 = 0x00;
    ET1 = 1;        // 使能定时器1中断
    TR1 = 1;        // 启动定时器1
}

/**
 * @brief  红外接收外部中断服务程序
 * @details 处理红外信号的下降沿中断，解码NEC协议的红外信号
 * @param  无
 * @return 无
 * @note   基于NEC红外协议解码，采用外部中断0接收信号，定时器1计时
 *         NEC协议特征：
 *         - 引导码：9ms低电平 + 4.5ms高电平
 *         - 逻辑0：560us低电平 + 560us高电平
 *         - 逻辑1：560us低电平 + 1.69ms高电平
 *         - 数据格式：地址码(8位) + 地址反码(8位) + 命令码(8位) + 命令反码(8位)
 */
void IR_Receive_ISR() interrupt 0
{
    unsigned int time = TH1 * 256 + TL1; // 计算时间间隔（us）
    TH1 = 0;     // 重置定时器1
    TL1 = 0;
    
    if (time >= 13500 && time <= 14500) // 引导码检测（9ms+4.5ms=13.5ms）
    {
        g_ir_bit_count = 0;   // 重置位数计数器
        g_ir_flag = 0;        // 重置解码完成标志
    }
    else if (time >= 1100 && time <= 1900) // 逻辑0检测（560us+560us=1.12ms）
    {
        // 写入逻辑0到相应位
        g_ir_code[g_ir_bit_count / 8] &= ~(0x01 << (g_ir_bit_count % 8));
        g_ir_bit_count++;     // 位数计数+1
    }
    else if (time >= 2200 && time <= 3000) // 逻辑1检测（560us+1.69ms=2.25ms）
    {
        // 写入逻辑1到相应位
        g_ir_code[g_ir_bit_count / 8] |= (0x01 << (g_ir_bit_count % 8));
        g_ir_bit_count++;     // 位数计数+1
    }
    
    if (g_ir_bit_count >= 32) // 接收完32位数据（4字节）
    {
        g_ir_bit_count = 0;   // 重置位数计数器
        g_ir_flag = 1;        // 设置解码完成标志
    }
}

/**
 * @brief  定时器1中断服务程序
 * @details 用于红外解码的计时和超时处理
 * @param  无
 * @return 无
 * @note   定时周期约为65.536ms（12MHz晶振）
 */
void Timer1_ISR() interrupt 3
{
    TH1 = 0;     // 重置定时器1
    TL1 = 0;
    g_ir_timer++; // 超时计数器+1
    
    if (g_ir_timer > 1000) // 超时检测（约65.5s）
    {
        g_ir_bit_count = 0;   // 重置位数计数器
        g_ir_flag = 0;        // 重置解码完成标志
    }
}

/**
 * @brief  红外遥控命令处理函数
 * @details 根据解码得到的命令码执行相应的操作
 * @param  无
 * @return 无
 */
void IR_Process()
{
    unsigned char cmd = g_ir_code[2]; // 获取命令码
    
    switch (cmd)
    {
        case IR_KEY_FORWARD:   // 前进命令
            g_current_dir = DIR_FORWARD;
            Motor_Forward();
            break;
        case IR_KEY_BACKWARD:  // 后退命令
            g_current_dir = DIR_BACKWARD;
            Motor_Backward();
            break;
        case IR_KEY_LEFT:      // 左转命令
            g_current_dir = DIR_LEFT;
            Motor_Left();
            break;
        case IR_KEY_RIGHT:     // 右转命令
            g_current_dir = DIR_RIGHT;
            Motor_Right();
            break;
        case IR_KEY_STOP:      // 停止命令
            g_current_dir = DIR_STOP;
            Motor_Stop();
            break;
        case IR_KEY_MODE:      // 模式切换命令
            Mode_Switch();
            break;
        case IR_KEY_SPEED_UP:  // 加速命令
            if (g_speed_level < 5) g_speed_level++; // 速度等级+1，上限5级
            Set_Speed(g_speed_level * 20); // 设置新速度
            break;
        case IR_KEY_SPEED_DOWN: // 减速命令
            if (g_speed_level > 1) g_speed_level--; // 速度等级-1，下限1级
            Set_Speed(g_speed_level * 20); // 设置新速度
            break;
        default:               // 未知命令
            break;
    }
}

/**
 * @brief  红外遥控解码处理函数
 * @details 检查解码完成标志，验证数据正确性，并调用命令处理函数
 * @param  无
 * @return 无
 * @note   数据验证通过地址码与地址反码、命令码与命令反码的关系进行
 */
void IR_Decode()
{
    if (g_ir_flag) // 检查解码完成标志
    {
        // 验证数据正确性：地址码 == 地址反码取反，命令码 == 命令反码取反
        if ((g_ir_code[0] == ~g_ir_code[1]) && (g_ir_code[2] == ~g_ir_code[3]))
        {
            IR_Process(); // 数据验证通过，处理命令
        }
        g_ir_flag = 0; // 重置解码完成标志
    }
}