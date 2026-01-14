#include <STC89C5xRC.H>
#include "PWM.h"
#include "Delay.h"

sbit PWM_PIN = P1^5;

unsigned char pwm_duty = 0;           // 当前占空比
unsigned char pwm_target_duty = 0;    // 目标占空比
unsigned char pwm_counter = 0;
unsigned char pwm_timer = 0;
unsigned char transition_step = 0;    // 过渡步长计数器

void PWM_Init(void)
{
    PWM_PIN = 0;
    pwm_duty = 0;
    pwm_target_duty = 0;
    pwm_counter = 0;
    pwm_timer = 0;
    transition_step = 0;
}

void PWM_SetDuty(unsigned char duty)
{
    if(duty > 100) duty = 100;
    pwm_target_duty = duty;
}

unsigned char PWM_GetDuty(void)
{
    return pwm_duty;
}

void PWM_Update(void)
{
    pwm_timer++;
    if(pwm_timer >= 1)  // 1ms周期，1kHz PWM频率
    {
        pwm_timer = 0;
        pwm_counter++;
        if(pwm_counter >= 100)
            pwm_counter = 0;
            
        if(pwm_counter < pwm_duty)
            PWM_PIN = 1;
        else
            PWM_PIN = 0;
            
        // 每5个PWM周期进行一次占空比调整，实现平滑过渡
        transition_step++;
        if(transition_step >= 5)
        {
            transition_step = 0;
            
            // 实现平滑过渡效果
            if(pwm_duty < pwm_target_duty)
            {
                pwm_duty += 1;  // 逐渐增加占空比
            }
            else if(pwm_duty > pwm_target_duty)
            {
                pwm_duty -= 1;  // 逐渐减少占空比
            }
        }
    }
}