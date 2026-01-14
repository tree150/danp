#include <STC89C5xRC.H>
#include "Timer.h"
#include "PWM.h"
#include "Key.h"

// 全局变量
unsigned int Timer_Count = 0;      // 定时器计数
unsigned char Timer_Millisecond = 0; // 定时器毫秒值（0-999）
unsigned char Clock_Hour = 12;     // 时钟小时
unsigned char Clock_Minute = 0;    // 时钟分钟
unsigned char Clock_Second = 0;    // 时钟秒
unsigned char Clock_Millisecond = 0; // 时钟毫秒值（0-999）

// 定时器专用变量
static unsigned int timer_ms_count = 0;  // 定时器毫秒计数(0-999)
static unsigned char timer_running = 0;  // 定时器运行状态, 0=停止, 1=运行

// 时钟专用变量  
static unsigned int clock_ms_count = 0;  // 时钟毫秒计数(0-999)

// 显示刷新标志
static unsigned char display_update_flag = 0; // 0=不需要更新，1=需要更新

// 时间数据校验和
static unsigned char time_checksum = 0;

// 显示检查计数器
static unsigned char display_check_count = 0;

// 计时结束提醒功能变量
static unsigned int preset_time_seconds = 0;  // 预设时间（秒）
static unsigned char time_up_flag = 0;        // 时间到标志，0=未到，1=已到

// 计算时间校验和
unsigned char CalculateTimeChecksum(TimeStruct time)
{
    return time.hour + time.minute + time.second + time.millisecond;
}

/**
  * @brief  定时器0初始化函数
  */
void Timer0_Init(void)
{
    // 设置定时器0为16位定时器模式
    TMOD &= 0xF0;   // 清除定时器0的模式位
    TMOD |= 0x01;   // 设置定时器0为模式1（16位定时器）
    
    // 设置定时初始值，1ms定时
    TL0 = 0x66;     // 定时器低8位
    TH0 = 0xFC;     // 定时器高8位，1ms @11.0592MHz
    
    // 初始化变量
    timer_ms_count = 0;
    Timer_Millisecond = 0;
    clock_ms_count = 0;
    Clock_Millisecond = 0;
    timer_running = 0;  // 初始状态为定时器停止
    
    ET0 = 1;        // 使能定时器0中断
    EA = 1;         // 开启总中断
    TR0 = 1;        // 启动定时器0
}

/**
  * @brief  定时器0中断服务函数
  */
void Timer0_Routine() interrupt 1
{
    // 重装定时器初始值
    TL0 = 0x66;
    TH0 = 0xFC;
    
    // 更新PWM
    PWM_Update();
    
    // 按键计时更新 - 简化后不需要
    
    // 定时器计数逻辑，仅在定时器运行时进行计数
    if(timer_running)
    {
        timer_ms_count++;
        if(timer_ms_count >= 1000)
        {
            timer_ms_count = 0;
            Timer_Count++;
            Timer_NotifyDisplayUpdate(); // 通知显示更新
            
            // 检查是否到达预设时间
            if(preset_time_seconds > 0 && Timer_Count >= preset_time_seconds)
            {
                time_up_flag = 1;
            }
        }
        Timer_Millisecond = timer_ms_count / 10; // 转换为0-99的毫秒显示值
    }
    
    // 时钟计数逻辑，始终运行
    clock_ms_count++;
    if(clock_ms_count >= 1000)
    {
        clock_ms_count = 0;
        Clock_Second++;       // 秒加1
        Timer_NotifyDisplayUpdate(); // 通知显示更新
        
        // 秒进位处理
        if(Clock_Second >= 60)
        {
            Clock_Second = 0;     // 秒归零
            Clock_Minute++;       // 分加1
            
            // 分进位处理
            if(Clock_Minute >= 60)
            {
                Clock_Minute = 0; // 分归零
                Clock_Hour++;     // 小时加1
                
                // 小时进位处理
                if(Clock_Hour >= 24)
                {
                    Clock_Hour = 0; // 小时归零（24小时制）
                }
            }
        }
    }
    Clock_Millisecond = clock_ms_count / 10; // 转换为0-99的毫秒显示值
    
    // 每50ms触发一次显示检查，确保显示更新及时
    display_check_count++;
    if(display_check_count >= 50)
    {
        display_check_count = 0;
        if(display_update_flag)
        {
            // 这里可以添加显示更新的具体代码，或由其他模块检查此标志
            display_update_flag = 0;
        }
    }
}

/**
  * @brief  开始计时函数
  */
void Timer_StartCount(void)
{
    timer_running = 1;  // 设置计时器运行标志
}

/**
  * @brief  停止计时函数
  */
void Timer_StopCount(void)
{
    timer_running = 0;  // 清除计时器运行标志
}

/**
  * @brief  重置计时器
  */
void Timer_ResetCount(void)
{
    Timer_Count = 0;      // 重置计数值
    timer_ms_count = 0;   // 重置毫秒计数
    timer_running = 0;    // 停止计时器
}

/**
  * @brief  获取计时器运行状态
  * @retval 1=运行，0=停止
  */
unsigned char Timer_IsRunning(void)
{
    return timer_running;
}

/**
  * @brief  获取完整时间（时:分:秒:毫秒）
  * @retval 时间结构体
  */
TimeStruct Timer_GetTime(void)
{
    TimeStruct time;
    time.hour = Timer_Count / 3600;
    time.minute = (Timer_Count % 3600) / 60;
    time.second = Timer_Count % 60;
    time.millisecond = Timer_Millisecond;
    return time;
}

/**
  * @brief  验证时间数据合理性
  * @param  time 要验证的时间数据
  * @retval 1=合理，0=不合理
  */
unsigned char Timer_ValidateTime(TimeStruct time)
{
    // 检查数值范围是否合理
    if(time.hour > 23 || time.minute > 59 || time.second > 59 || time.millisecond > 99)
    {
        return 0;
    }
    return 1;
}

/**
  * @brief  通知显示模块更新
  */
void Timer_NotifyDisplayUpdate(void)
{
    display_update_flag = 1;
    // 可以在这里添加更多通知逻辑，如触发显示中断等
}

/**
  * @brief  设置预设时间
  * @param  preset_time 预设时间结构体
  */
void Timer_SetPresetTime(TimeStruct preset_time)
{
    // 转换预设时间为秒数
    preset_time_seconds = (preset_time.hour * 3600) + 
                          (preset_time.minute * 60) + 
                          preset_time.second;
    
    // 清除时间到标志
    time_up_flag = 0;
}

/**
  * @brief  检查是否到达预设时间
  * @retval 1=时间到，0=未到
  */
unsigned char Timer_IsTimeUp(void)
{
    return time_up_flag;
}

/**
  * @brief  清除时间到标志
  */
void Timer_ClearTimeUpFlag(void)
{
    time_up_flag = 0;
}

