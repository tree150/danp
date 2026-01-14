#ifndef __TIMER_H__
#define __TIMER_H__

// 时间结构体定义
typedef struct {
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    unsigned char millisecond;
} TimeStruct;

// 定时器功能函数声明
void Timer0_Init(void);                    // 初始化定时器0
void Timer_StartCount(void);               // 开始计时
void Timer_StopCount(void);                // 停止计时
void Timer_ResetCount(void);               // 重置计时器
unsigned char Timer_IsRunning(void);       // 获取计时器运行状态
TimeStruct Timer_GetTime(void);            // 获取完整时间（时:分:秒:毫秒）
unsigned char Timer_ValidateTime(TimeStruct time); // 验证时间数据合理性
void Timer_NotifyDisplayUpdate(void);      // 通知显示模块更新

// 计时结束提醒功能函数声明
void Timer_SetPresetTime(TimeStruct preset_time); // 设置预设时间
unsigned char Timer_IsTimeUp(void);        // 检查是否到达预设时间
void Timer_ClearTimeUpFlag(void);          // 清除时间到标志

// 全局变量声明
extern unsigned int Timer_Count;           // 计时器计数值（秒）
extern unsigned char Timer_Millisecond;    // 计时器毫秒值（0-999）
extern unsigned char Clock_Hour;           // 时钟小时
extern unsigned char Clock_Minute;         // 时钟分钟
extern unsigned char Clock_Second;         // 时钟秒
extern unsigned char Clock_Millisecond;    // 时钟毫秒

#endif