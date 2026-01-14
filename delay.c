/**
 * @file delay.c
 * @brief 延时函数实现文件
 * @details 提供毫秒级和微秒级延时函数的具体实现，基于STC89C52RC芯片的时钟频率
 * @author Trae AI
 * @date 2026-01-15
 * @note 延时函数基于12MHz晶振频率设计，实际延时时间会受编译器优化和芯片工作电压影响
 */
#include "delay.h"
#include <intrins.h>

/**
 * @brief 毫秒级延时函数
 * @param ms 延时时间，单位为毫秒
 * @return 无
 * @note 基于12MHz晶振频率，通过双层循环实现延时
 */
void Delay(unsigned int ms)
{
    unsigned int i, j;
    // 外层循环控制毫秒数
    for (i = ms; i > 0; i--)
        // 内层循环控制1ms的延时（约110个机器周期）
        for (j = 110; j > 0; j--);
}

/**
 * @brief 10微秒级延时函数
 * @param us 延时时间，单位为10微秒
 * @return 无
 * @note 使用_nop_()指令实现精确延时，每个_nop_()指令约1us
 */
void Delay10us(unsigned int us)
{
    while (us--)
    {
        // 5个_nop_()指令约5us，循环一次实现约10us延时
        _nop_();
        _nop_();
        _nop_();
        _nop_();
        _nop_();
    }
}