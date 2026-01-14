#include <STC89C5xRC.H>
#include "LCD1602.h"
#include "Delay.h"

void main()
{
    LCD_Init();
    
    // 测试单个中文字符
    unsigned char chinese_char[] = "计";
    LCD_ShowString(1, 1, chinese_char);
    
    // 测试中文字符串
    LCD_ShowString(2, 1, "计时器功能");
    
    while(1);
}