#include <STC89C5xRC.H>
#include "LCD1602.h"
#include "Delay.h"

void main()
{
    LCD_Init();
    
    // 测试显示ASCII字符
    LCD_ShowString(1, 1, "ASCII Test:");
    LCD_ShowString(2, 1, "ABCDEFGHIJKLMNOP");
    
    while(1);
}