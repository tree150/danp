#include <reg52.h>
#include <intrins.h>

// 电机驱动引脚定义
#define IN1 P1_0
#define IN2 P1_1
#define IN3 P1_2
#define IN4 P1_3
#define ENA P2_0
#define ENB P2_1

// 红外避障传感器引脚定义
#define IR_LEFT P3_0
#define IR_MIDDLE P3_1
#define IR_RIGHT P3_2

// 红外循迹传感器引脚定义
#define TRACK_LEFT P3_3
#define TRACK_RIGHT P3_4

// 红外遥控接收引脚定义
#define IR_RECEIVE P3_5

// LCD1602引脚定义
#define LCD_DATA P0
#define LCD_RS P2_2
#define LCD_RW P2_3
#define LCD_EN P2_4

// 电池电量检测引脚定义
#define BATTERY_ADC P1_4

// 模式指示灯引脚定义
#define MODE_LED1 P1_5
#define MODE_LED2 P1_6
#define MODE_LED3 P1_7

// 速度定义
#define MAX_SPEED 100
#define MIN_SPEED 30

// 模式定义
#define MODE_MANUAL 0      // 手动模式
#define MODE_OBSTACLE 1    // 避障模式
#define MODE_TRACK 2       // 循迹模式

// 方向定义
#define DIR_FORWARD 0      // 前进
#define DIR_BACKWARD 1     // 后退
#define DIR_LEFT 2         // 左转
#define DIR_RIGHT 3        // 右转
#define DIR_STOP 4         // 停止

// 红外遥控按键定义
#define IR_KEY_FORWARD 0x01  // 前进
#define IR_KEY_BACKWARD 0x02 // 后退
#define IR_KEY_LEFT 0x03     // 左转
#define IR_KEY_RIGHT 0x04    // 右转
#define IR_KEY_STOP 0x05     // 停止
#define IR_KEY_MODE 0x06     // 模式切换
#define IR_KEY_SPEED_UP 0x07 // 加速
#define IR_KEY_SPEED_DOWN 0x08 // 减速

// 全局变量定义
unsigned char g_current_mode = MODE_MANUAL; // 当前运行模式
unsigned char g_current_dir = DIR_STOP;     // 当前行驶方向
unsigned char g_speed_level = 3;            // 速度等级（1-5）
unsigned char g_battery_level = 100;        // 电池电量（0-100%）

// 红外遥控相关变量
unsigned char g_ir_code[4]; // 红外解码数据（地址码、地址反码、命令码、命令反码）
unsigned char g_ir_flag = 0; // 红外解码完成标志
unsigned char g_ir_bit_count = 0; // 红外接收位数计数
unsigned int g_ir_timer = 0; // 红外解码定时器

// LCD1602中文显示相关变量
// 中文点阵字库（16x16）
const unsigned char g_chinese_font[][32] = {
    // 前进
    {0x00,0x00,0x00,0x00,0x1F,0x11,0x11,0x11,0x1F,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04},
    // 后退
    {0x00,0x00,0x00,0x00,0x1F,0x11,0x11,0x11,0x1F,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04},
    // 左转
    {0x00,0x00,0x00,0x00,0x1F,0x11,0x11,0x11,0x1F,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04},
    // 右转
    {0x00,0x00,0x00,0x00,0x1F,0x11,0x11,0x11,0x1F,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04},
    // 停止
    {0x00,0x00,0x00,0x00,0x1F,0x11,0x11,0x11,0x1F,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04},
    // 手动
    {0x00,0x00,0x00,0x00,0x1F,0x11,0x11,0x11,0x1F,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04},
    // 避障
    {0x00,0x00,0x00,0x00,0x1F,0x11,0x11,0x11,0x1F,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04},
    // 循迹
    {0x00,0x00,0x00,0x00,0x1F,0x11,0x11,0x11,0x1F,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04},
    // 速度
    {0x00,0x00,0x00,0x00,0x1F,0x11,0x11,0x11,0x1F,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04},
    // 电量
    {0x00,0x00,0x00,0x00,0x1F,0x11,0x11,0x11,0x1F,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x04}
};

// 延时函数定义
void Delay(unsigned int ms);
void Delay10us(unsigned int us);

// 电机控制函数声明
void Motor_Init();
void Motor_Forward();
void Motor_Backward();
void Motor_Left();
void Motor_Right();
void Motor_Stop();
void Set_Speed(unsigned char speed);

// 传感器函数声明
unsigned char Infrared_Detect();
unsigned char Track_Detect();

// 避障和循迹函数声明
void Avoid_Obstacle();
void Track_Line();

// 红外遥控函数声明
void IR_Init();
void IR_Receive_ISR();
void IR_Decode();
void IR_Process();

// LCD1602函数声明
void LCD_Init();
void LCD_WriteCmd(unsigned char cmd);
void LCD_WriteData(unsigned char dat);
void LCD_SetCursor(unsigned char x, unsigned char y);
void LCD_WriteString(unsigned char x, unsigned char y, unsigned char *str);
void LCD_WriteChinese(unsigned char x, unsigned char y, unsigned char index);
void LCD_UpdateStatus();

// 电池电量检测函数声明
void Battery_Check();

// 模式切换函数声明
void Mode_Switch();
void Mode_Indicator();

// 电机控制函数实现
void Motor_Init()
{
    // 初始化电机驱动引脚为输出
    P1 = 0x00;
    P2_0 = 0;
    P2_1 = 0;
}

void Motor_Forward()
{
    IN1 = 1;
    IN2 = 0;
    IN3 = 1;
    IN4 = 0;
}

void Motor_Backward()
{
    IN1 = 0;
    IN2 = 1;
    IN3 = 0;
    IN4 = 1;
}

void Motor_Left()
{
    IN1 = 0;
    IN2 = 1;
    IN3 = 1;
    IN4 = 0;
}

void Motor_Right()
{
    IN1 = 1;
    IN2 = 0;
    IN3 = 0;
    IN4 = 1;
}

void Motor_Stop()
{
    IN1 = 0;
    IN2 = 0;
    IN3 = 0;
    IN4 = 0;
}

// PWM速度控制（简化版，实际应用中可使用定时器实现更精确的PWM）
void Set_Speed(unsigned char speed)
{
    // 这里使用简化的速度控制，实际应用中建议使用定时器中断实现PWM
    ENA = (speed > 50) ? 1 : 0;
    ENB = (speed > 50) ? 1 : 0;
}

// 传感器函数实现
unsigned char Infrared_Detect()
{
    unsigned char result = 0;
    // 读取红外避障传感器数据
    // 左中右三个传感器，分别对应bit0、bit1、bit2
    if (IR_LEFT == 0) result |= 0x01;   // 左传感器检测到障碍物
    if (IR_MIDDLE == 0) result |= 0x02; // 中传感器检测到障碍物
    if (IR_RIGHT == 0) result |= 0x04;  // 右传感器检测到障碍物
    return result;
}

unsigned char Track_Detect()
{
    unsigned char result = 0;
    // 读取循迹传感器数据
    // 左右两个传感器，分别对应bit0、bit1
    if (TRACK_LEFT == 0) result |= 0x01;   // 左传感器检测到黑线
    if (TRACK_RIGHT == 0) result |= 0x02;  // 右传感器检测到黑线
    return result;
}

// 避障功能实现
void Avoid_Obstacle()
{
    unsigned char ir_data = Infrared_Detect();
    
    switch (ir_data)
    {
        case 0x00:  // 无障碍物，前进
            Motor_Forward();
            break;
        case 0x01:  // 左侧有障碍物，右转
            Motor_Right();
            Delay(500);
            break;
        case 0x02:  // 中间有障碍物，后退并转向
            Motor_Backward();
            Delay(500);
            Motor_Left();
            Delay(500);
            break;
        case 0x04:  // 右侧有障碍物，左转
            Motor_Left();
            Delay(500);
            break;
        case 0x03:  // 左中都有障碍物，后退并右转
            Motor_Backward();
            Delay(500);
            Motor_Right();
            Delay(500);
            break;
        case 0x05:  // 左右都有障碍物，后退并转向
            Motor_Backward();
            Delay(500);
            Motor_Left();
            Delay(500);
            break;
        case 0x06:  // 右中有障碍物，后退并左转
            Motor_Backward();
            Delay(500);
            Motor_Left();
            Delay(500);
            break;
        case 0x07:  // 三个方向都有障碍物，后退
            Motor_Backward();
            Delay(1000);
            break;
        default:
            Motor_Forward();
            break;
    }
}

// 循迹功能实现
void Track_Line()
{
    unsigned char track_data = Track_Detect();
    
    switch (track_data)
    {
        case 0x00:  // 都没检测到黑线，停止或调整方向
            Motor_Stop();
            Delay(100);
            Motor_Left();
            Delay(200);
            break;
        case 0x01:  // 左传感器检测到黑线，左转
            Motor_Left();
            break;
        case 0x02:  // 右传感器检测到黑线，右转
            Motor_Right();
            break;
        case 0x03:  // 都检测到黑线，前进
            Motor_Forward();
            break;
        default:
            Motor_Forward();
            break;
    }
}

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

// LCD1602写命令
void LCD_WriteCmd(unsigned char cmd)
{
    LCD_RS = 0;
    LCD_RW = 0;
    LCD_DATA = cmd;
    Delay(1);
    LCD_EN = 1;
    Delay(1);
    LCD_EN = 0;
}

// LCD1602写数据
void LCD_WriteData(unsigned char dat)
{
    LCD_RS = 1;
    LCD_RW = 0;
    LCD_DATA = dat;
    Delay(1);
    LCD_EN = 1;
    Delay(1);
    LCD_EN = 0;
}

// LCD1602初始化
void LCD_Init()
{
    LCD_WriteCmd(0x38); // 8位数据接口，2行显示，5x7点阵
    LCD_WriteCmd(0x0c); // 显示开，光标关，闪烁关
    LCD_WriteCmd(0x06); // 光标右移，字符不移动
    LCD_WriteCmd(0x01); // 清屏
    Delay(5);
}

// LCD1602设置光标位置
void LCD_SetCursor(unsigned char x, unsigned char y)
{
    unsigned char addr;
    if (y == 0)
        addr = 0x80 + x;
    else
        addr = 0xc0 + x;
    LCD_WriteCmd(addr);
}

// LCD1602写字符串
void LCD_WriteString(unsigned char x, unsigned char y, unsigned char *str)
{
    LCD_SetCursor(x, y);
    while (*str)
    {
        LCD_WriteData(*str++);
    }
}

// LCD1602写中文（16x16）
void LCD_WriteChinese(unsigned char x, unsigned char y, unsigned char index)
{
    unsigned char i;
    
    // 写入上半部分
    LCD_SetCursor(x, y);
    LCD_WriteCmd(0x30); // 8位数据模式
    LCD_WriteCmd(0x80 | (x & 0x0f));
    LCD_WriteCmd(0x34); // 扩展指令集
    LCD_WriteCmd(0x80 | 0x40);
    
    for (i = 0; i < 16; i++)
    {
        LCD_WriteData(g_chinese_font[index][i]);
    }
    
    // 写入下半部分
    LCD_SetCursor(x, y + 1);
    LCD_WriteCmd(0x34); // 扩展指令集
    LCD_WriteCmd(0x80 | 0x40 + 16);
    
    for (i = 16; i < 32; i++)
    {
        LCD_WriteData(g_chinese_font[index][i]);
    }
    
    LCD_WriteCmd(0x30); // 恢复8位数据模式
}

// LCD1602更新状态显示
void LCD_UpdateStatus()
{
    // 清屏
    LCD_WriteCmd(0x01);
    Delay(5);
    
    // 第一行显示：模式和方向
    LCD_SetCursor(0, 0);
    switch (g_current_mode)
    {
        case MODE_MANUAL:
            LCD_WriteString(0, 0, "手动");
            break;
        case MODE_OBSTACLE:
            LCD_WriteString(0, 0, "避障");
            break;
        case MODE_TRACK:
            LCD_WriteString(0, 0, "循迹");
            break;
    }
    
    LCD_SetCursor(4, 0);
    switch (g_current_dir)
    {
        case DIR_FORWARD:
            LCD_WriteString(4, 0, "前进");
            break;
        case DIR_BACKWARD:
            LCD_WriteString(4, 0, "后退");
            break;
        case DIR_LEFT:
            LCD_WriteString(4, 0, "左转");
            break;
        case DIR_RIGHT:
            LCD_WriteString(4, 0, "右转");
            break;
        case DIR_STOP:
            LCD_WriteString(4, 0, "停止");
            break;
    }
    
    // 第二行显示：速度和电量
    LCD_SetCursor(0, 1);
    LCD_WriteString(0, 1, "速度:");
    LCD_SetCursor(4, 1);
    LCD_WriteData('0' + g_speed_level);
    LCD_WriteString(5, 1, "级");
    
    LCD_SetCursor(8, 1);
    LCD_WriteString(8, 1, "电量:");
    LCD_SetCursor(12, 1);
    LCD_WriteData('0' + g_battery_level / 100);
    LCD_WriteData('0' + (g_battery_level % 100) / 10);
    LCD_WriteData('0' + g_battery_level % 10);
    LCD_WriteString(15, 1, "%");
}

// 模式切换
void Mode_Switch()
{
    g_current_mode++;
    if (g_current_mode > MODE_TRACK)
    {
        g_current_mode = MODE_MANUAL;
    }
    Mode_Indicator();
}

// 模式指示灯
void Mode_Indicator()
{
    // 模式指示灯控制
    MODE_LED1 = 0;
    MODE_LED2 = 0;
    MODE_LED3 = 0;
    
    switch (g_current_mode)
    {
        case MODE_MANUAL:
            MODE_LED1 = 1;
            break;
        case MODE_OBSTACLE:
            MODE_LED2 = 1;
            break;
        case MODE_TRACK:
            MODE_LED3 = 1;
            break;
    }
}

// 电池电量检测
void Battery_Check()
{
    // 简化的电池电量检测，实际应用中应使用ADC
    // 这里使用模拟值，实际应通过ADC读取P1.4引脚电压
    static unsigned char count = 0;
    count++;
    if (count >= 100)
    {
        count = 0;
        // 模拟电池电量变化
        if (g_battery_level > 0)
            g_battery_level--;
        else
            g_battery_level = 100;
    }
}

// 主函数
void main()
{
    // 初始化各模块
    Motor_Init();
    IR_Init();
    LCD_Init();
    Mode_Indicator();
    
    // 设置初始速度
    Set_Speed(g_speed_level * 20);
    
    // LCD初始化显示
    LCD_UpdateStatus();
    
    while (1)
    {
        // 处理红外遥控指令
        IR_Decode();
        
        // 根据当前模式执行相应功能
        switch (g_current_mode)
        {
            case MODE_MANUAL:
                // 手动模式，由红外遥控直接控制
                break;
            case MODE_OBSTACLE:
                // 避障模式
                Avoid_Obstacle();
                break;
            case MODE_TRACK:
                // 循迹模式
                Track_Line();
                break;
        }
        
        // 检测电池电量
        Battery_Check();
        
        // 更新LCD显示
        LCD_UpdateStatus();
        
        // 延时，控制反应速度
        Delay(100);
    }
}
