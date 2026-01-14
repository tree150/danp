#include <STC89C5xRC.H>
#include "LCD1602.h"
#include "Delay.h"
#include "Key.h"
#include "PWM.h"
#include "Timer.h"
#include "UART.h"
#include "menu.h"

sbit LED = P2^0;
unsigned char current_selection = 1;

void MainMenu(void)
{
    unsigned char key;
    unsigned char last_selection;
    
    LCD_Init();
    current_selection = 1;
    last_selection = 0;
    
    while(1)
    {
        if(current_selection != last_selection)
        {
            if(current_selection == 1)
            {
                LCD_ShowString(1,1,"*1.LED         ");
                LCD_ShowString(2,1," 2.UART 3.Timer");
            }
            else if(current_selection == 2)
            {
                LCD_ShowString(1,1," 1.LED         ");
                LCD_ShowString(2,1,"*2.UART 3.Timer");
            }
            else if(current_selection == 3)
            {
                LCD_ShowString(1,1," 1.LED         ");
                LCD_ShowString(2,1," 2.UART*3.Timer");
            }
            last_selection = current_selection;
        }
        
        key = Key();
        
        if(key == 1)
        {
            if(current_selection == 1) LED_Func();
            if(current_selection == 2) UART_Func();
            if(current_selection == 3) Timer_Func();
            LCD_Init();
            last_selection = 0;
            current_selection = 1;
        }
        else if(key == 2)
        {
            current_selection++;
            if(current_selection > 3) current_selection = 1;
            Delay(80);
        }
        
        Delay(10);
    }
}

void LED_Func(void)
{
    unsigned char key;
    unsigned char sub_selection;
    unsigned char last_sub_selection;
    
    LCD_Init();
    sub_selection = 1;
    last_sub_selection = 0;
    
    while(1)
    {
        if(sub_selection != last_sub_selection)
        {
            if(sub_selection == 1)
            {
                LCD_ShowString(1,1,"LED Switch     ");
                LCD_ShowString(2,1,"*ON  OFF Back  ");
            }
            else if(sub_selection == 2)
            {
                LCD_ShowString(1,1,"PWM Control    ");
                LCD_ShowString(2,1,"*Adjust Back   ");
            }
            else if(sub_selection == 3)
            {
                LCD_ShowString(1,1,"Back to Main   ");
                LCD_ShowString(2,1,"*Yes           ");
            }
            last_sub_selection = sub_selection;
        }
        
        key = Key();
        
        if(key == 1)
        {
            if(sub_selection == 1) LED_Switch();
            if(sub_selection == 2) PWM_Control();
            if(sub_selection == 3) return;
            LCD_Init();
            last_sub_selection = 0;
        }
        else if(key == 2)
        {
            sub_selection++;
            if(sub_selection > 3) sub_selection = 1;
            Delay(80);
        }
        else if(key == 3)
        {
            return;
        }
        
        Delay(10);
    }
}

void LED_Switch(void)
{
    unsigned char key;
    unsigned char led_on;
    unsigned char last_led_state;
    
    LCD_Init();
    LED = 1;
    led_on = 0;
    last_led_state = 2;
    
    while(1)
    {
        if(led_on != last_led_state)
        {
            if(led_on)
            {
                LCD_ShowString(1,1,"LED: ON        ");
                LED = 0;
            }
            else
            {
                LCD_ShowString(1,1,"LED: OFF       ");
                LED = 1;
            }
            LCD_ShowString(2,1,"OK:Toggle  Back");
            last_led_state = led_on;
        }
        
        key = Key();
        
        if(key == 1)
        {
            led_on = !led_on;
            Delay(80);
        }
        else if(key == 3)
        {
            LED = 1;
            return;
        }
        
        Delay(10);
    }
}

void PWM_Control(void)
{
    unsigned char key;
    unsigned char brightness;
    unsigned char last_brightness;
    
    LCD_Init();
    brightness = 0;
    last_brightness = 255;
    
    while(1)
    {
        if(brightness != last_brightness)
        {
            LCD_ShowString(1,1,"PWM Control    ");
            LCD_ShowNum(2,1,brightness,3);
            LCD_ShowString(2,4,"%   + - Back");
            PWM_SetDuty(brightness);
            last_brightness = brightness;
        }
        
        key = Key();
        
        if(key == 1)
        {
            if(brightness < 100) brightness = brightness + 10;
            Delay(80);
        }
        else if(key == 2)
        {
            if(brightness > 0) brightness = brightness - 10;
            Delay(80);
        }
        else if(key == 3)
        {
            PWM_SetDuty(0);
            return;
        }
        
        Delay(10);
    }
}

void UART_Func(void)
{
    unsigned char key;
    unsigned char sub_selection;
    unsigned char last_sub_selection;
    
    LCD_Init();
    UART_Init();
    sub_selection = 1;
    last_sub_selection = 0;
    
    while(1)
    {
        if(sub_selection != last_sub_selection)
        {
            if(sub_selection == 1)
            {
                LCD_ShowString(1,1,"UART Send      ");
                LCD_ShowString(2,1,"*Send Msg      ");
            }
            else if(sub_selection == 2)
            {
                LCD_ShowString(1,1,"UART Receive   ");
                LCD_ShowString(2,1,"*Show Data     ");
            }
            else if(sub_selection == 3)
            {
                LCD_ShowString(1,1,"Back to Main   ");
                LCD_ShowString(2,1,"*Yes           ");
            }
            last_sub_selection = sub_selection;
        }
        
        key = Key();
        
        if(key == 1)
        {
            if(sub_selection == 1) UART_SendMenu();
            if(sub_selection == 2) UART_ReceiveMenu();
            if(sub_selection == 3) return;
            LCD_Init();
            last_sub_selection = 0;
        }
        else if(key == 2)
        {
            sub_selection++;
            if(sub_selection > 3) sub_selection = 1;
            Delay(80);
        }
        else if(key == 3)
        {
            return;
        }
        
        Delay(10);
    }
}

void UART_SendMenu(void)
{
    unsigned char key;
    unsigned char msg_selection;
    unsigned char last_msg_selection;
    unsigned char counter;
    
    LCD_Init();
    msg_selection = 1;
    last_msg_selection = 0;
    counter = 0;
    
    while(1)
    {
        if(msg_selection != last_msg_selection)
        {
            LCD_ShowString(1,1,"Send to ISP:    ");
            
            if(msg_selection == 1) LCD_ShowString(2,1,">Hello World   ");
            else if(msg_selection == 2) LCD_ShowString(2,1,">MCU Info      ");
            else if(msg_selection == 3) LCD_ShowString(2,1,">Test Data     ");
            else if(msg_selection == 4) LCD_ShowString(2,1,">Counter       ");
            else if(msg_selection == 5) LCD_ShowString(2,1,">Back          ");
            
            last_msg_selection = msg_selection;
        }
        
        key = Key();
        
        if(key == 1)
        {
            if(msg_selection == 1)
            {
                UART_SendString("Hello from STC89C52!");
                LCD_ShowString(1,1,"Sent: Hello    ");
                Delay(1000);
            }
            else if(msg_selection == 2)
            {
                UART_SendString("MCU: STC89C52RC");
                UART_SendString("Freq: 11.0592MHz");
                UART_SendString("UART: 9600 8N1");
                LCD_ShowString(1,1,"Sent: MCU Info ");
                Delay(1000);
            }
            else if(msg_selection == 3)
            {
                UART_SendString("Test Message 123");
                UART_SendString("ABCDEFGHIJKLMNOP");
                LCD_ShowString(1,1,"Sent: Test Data");
                Delay(1000);
            }
            else if(msg_selection == 4)
            {
                UART_SendString("Counter: ");
                UART_SendNumber(counter);
                counter = counter + 1;
                LCD_ShowString(1,1,"Sent: Counter  ");
                Delay(1000);
            }
            else if(msg_selection == 5)
            {
                return;
            }
            LCD_Init();
            last_msg_selection = 0;
        }
        else if(key == 2)
        {
            msg_selection++;
            if(msg_selection > 5) msg_selection = 1;
            Delay(80);
        }
        else if(key == 3)
        {
            return;
        }
        
        Delay(10);
    }
}

void UART_ReceiveMenu(void)
{
    unsigned char key;
    
    LCD_Init();
    UART_ClearBuffer();
    
    while(1)
    {
        LCD_ShowString(1,1,"UART Receive   ");
        LCD_ShowString(2,1,"Waiting...     ");
        
        if(UART_HasCompleteLine())
        {
            LCD_ShowString(1,1,"Received:      ");
            LCD_ShowString(2,1,UART_GetBuffer());
            UART_ClearBuffer();
        }
        
        key = Key();
        
        if(key == 3)
        {
            return;
        }
        
        Delay(30);
    }
}

void Timer_Func(void)
{
    unsigned char key;
    unsigned char sub_selection;
    unsigned char last_sub_selection;
    
    LCD_Init();
    Timer0_Init();
    sub_selection = 1;
    last_sub_selection = 0;
    
    while(1)
    {
        if(sub_selection != last_sub_selection)
        {
            if(sub_selection == 1)
            {
                LCD_ShowString(1,1,"Timer Counter  ");
                LCD_ShowString(2,1,"*Start/Stop    ");
            }
            else if(sub_selection == 2)
            {
                LCD_ShowString(1,1,"Clock System   ");
                LCD_ShowString(2,1,"*Show Time     ");
            }
            else if(sub_selection == 3)
            {
                LCD_ShowString(1,1,"Back to Main   ");
                LCD_ShowString(2,1,"*Yes           ");
            }
            last_sub_selection = sub_selection;
        }
        
        key = Key();
        
        if(key == 1)
        {
            if(sub_selection == 1) Timer_Counter();
            if(sub_selection == 2) Clock_System();
            if(sub_selection == 3) return;
            LCD_Init();
            last_sub_selection = 0;
        }
        else if(key == 2)
        {
            sub_selection++;
            if(sub_selection > 3) sub_selection = 1;
            Delay(80);
        }
        else if(key == 3)
        {
            return;
        }
        
        Delay(10);
    }
}

void Timer_Counter(void)
{
    unsigned char key;
    unsigned char last_count_0;
    unsigned char last_count_1;
    unsigned int seconds;
    TimeStruct time;
    
    LCD_Init();
    Timer_ResetCount();
    last_count_0 = 255;
    last_count_1 = 255;
    seconds = 0;
    
    while(1)
    {
        time = Timer_GetTime();
        seconds = Timer_Count;
        
        if(time.second != last_count_0 || time.minute != last_count_1)
        {
            LCD_ShowString(1,1,"Timer:         ");
            LCD_ShowNum(1,8,time.hour,2);
            LCD_ShowString(1,10,":");
            LCD_ShowNum(1,11,time.minute,2);
            LCD_ShowString(1,13,":");
            LCD_ShowNum(1,14,time.second,2);
            LCD_ShowString(2,1,"OK:Start  Back");
            last_count_0 = time.second;
            last_count_1 = time.minute;
        }
        
        key = Key();
        
        if(key == 1)
        {
            if(Timer_IsRunning())
            {
                Timer_StopCount();
                LCD_ShowString(2,1,"OK:Resume Back");
            }
            else
            {
                Timer_StartCount();
                LCD_ShowString(2,1,"OK:Stop   Back");
            }
            Delay(80);
        }
        else if(key == 3)
        {
            Timer_StopCount();
            return;
        }
        
        Delay(30);
    }
}

void Clock_System(void)
{
    unsigned char key;
    unsigned char last_second;
    TimeStruct time;
    
    LCD_Init();
    Timer_StopCount();
    last_second = 255;
    
    while(1)
    {
        time = Timer_GetTime();
        
        if(time.second != last_second)
        {
            LCD_ShowString(1,1,"Clock:         ");
            LCD_ShowNum(1,8,time.hour,2);
            LCD_ShowString(1,10,":");
            LCD_ShowNum(1,11,time.minute,2);
            LCD_ShowString(1,13,":");
            LCD_ShowNum(1,14,time.second,2);
            LCD_ShowString(2,1,"           Back");
            last_second = time.second;
        }
        
        key = Key();
        
        if(key == 3)
        {
            return;
        }
        
        Delay(100);
    }
}
