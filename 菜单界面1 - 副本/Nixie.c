#include <STC89C5xRC.H>
#include "Delay.h"
#include "Nixie.h"

// 数码管段码表 (共阴极, 0~F, -, 熄灭)
unsigned char NixieTable[] = {
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F, // 9
    0x40, // -
    0x77, // A
    0x7C, // b
    0x39, // C
    0x5E, // d
    0x79, // E
    0x71, // F
    0x00  // 熄灭
};

// 数码管显示缓冲区
unsigned char Nixie_Buffer[8] = {17, 17, 17, 17, 17, 17, 17, 17}; // 初始全熄灭

// 显示状态快照（用于状态对比）
static unsigned char Nixie_LastBuffer[8] = {17, 17, 17, 17, 17, 17, 17, 17};

// 当前扫描的数码管位置
static unsigned char Nixie_ScanIndex = 0;

// 亮度控制
static unsigned char Nixie_Brightness = NIXIE_DEFAULT_BRIGHTNESS;

// 刷新频率控制
static unsigned char Nixie_RefreshRate = NIXIE_DEFAULT_REFRESH_RATE;
static unsigned int Nixie_RefreshCounter = 0;
static unsigned int Nixie_RefreshInterval = 25; // 40Hz = 25ms间隔

// 更新标志
static unsigned char Nixie_UpdateFlag = 0; 

// 状态变化检测
static unsigned char Nixie_CheckStateChange(void)
{
    unsigned char i;
    for(i = 0; i < 8; i++)
    {
        if(Nixie_Buffer[i] != Nixie_LastBuffer[i])
        {
            return 1; // 状态发生变化
        }
    }
    return 0; // 状态未发生变化
}

// 更新状态快照
static void Nixie_UpdateState(void)
{
    unsigned char i;
    for(i = 0; i < 8; i++)
    {
        Nixie_LastBuffer[i] = Nixie_Buffer[i];
    }
}

/**
  * @brief  数码管显示初始化
  */
void Nixie_Init(void)
{
    unsigned char p2_save; // 保存P2端口状态
    
    // 保存当前P2端口状态
    p2_save = P2;
    
    // 初始化数码管控制端口
    P0 = 0x00;  // 段码口初始化为0
    P2 &= 0x1F; // 位选口(P22-P24)初始化为0
    P2 |= 0xE0; // 位选口设置为1 (关闭所有数码管)
    
    // 恢复P2端口的原始状态
    P2 = (P2 & 0xE0) | (p2_save & 0x1F);
}

/**
  * @brief  设置数码管显示的数字
  * @param  Location 要显示的位置，范围：1~8
  * @param  Number 要显示的数字，范围：0~9, 10='-', 11='A', 12='b', 13='C', 14='d', 15='E', 16='F', 17=熄灭
  */
void Nixie_SetNumber(unsigned char Location, unsigned char Number)
{
    if (Location >= 1 && Location <= 8)
    {
        Nixie_Buffer[Location - 1] = Number;
    }
}

/**
  * @brief  更新数码管显示（在定时器中断中调用）
  * @note   该函数应该以较高频率调用（推荐1000Hz以上）
  */
void Nixie_Update(void)
{
    unsigned char p2_save; // 保存P2端口状态
    
    // 检查是否需要更新显示
    if (Nixie_UpdateFlag || Nixie_CheckStateChange())
    {
        // 保存当前P2端口状态
        p2_save = P2;
        
        // 关闭当前数码管（仅操作位选相关位）
        P2 |= 0xE0; // 将位选口(P22-P24)全部置1
        
        // 清除段码
        P0 = 0x00;
        
        // 更新扫描索引
        Nixie_ScanIndex++;
        if (Nixie_ScanIndex >= 8)
        {
            Nixie_ScanIndex = 0;
            
            // 完成一轮扫描后，更新状态快照并清除更新标志
            Nixie_UpdateState();
            Nixie_UpdateFlag = 0;
        }
        
        // 选择当前数码管
        // P24=P2^5, P23=P2^4, P22=P2^3
        // 先清零位选相关位，再设置特定值
        P2 = (P2 & 0x1F); // 仅清除位选口(P22-P24)之前的状态
        
        // 设置当前数码管的位置（仅修改位选相关位）
        switch(Nixie_ScanIndex)
        {
            case 0: P2 |= 0x60; break; // 位置1 (P24=0, P23=1, P22=1)
            case 1: P2 |= 0xC0; break; // 位置2 (P24=1, P23=1, P22=0)
            case 2: P2 |= 0xA0; break; // 位置3 (P24=1, P23=0, P22=1)
            case 3: P2 |= 0x80; break; // 位置4 (P24=1, P23=0, P22=0)
            case 4: P2 |= 0x40; break; // 位置5 (P24=0, P23=1, P22=0)
            case 5: P2 |= 0x20; break; // 位置6 (P24=0, P23=0, P22=1)
            case 6: P2 |= 0x00; break; // 位置7 (P24=0, P23=0, P22=0)
            case 7: P2 |= 0xE0; break; // 位置8 (P24=1, P23=1, P22=1)
        }
        
        // 输出段码（应用亮度控制）
        P0 = NixieTable[Nixie_Buffer[Nixie_ScanIndex]] & Nixie_Brightness;
        
        // 恢复P2端口的原始状态，避免影响LCD等其他设备
        P2 = p2_save;
    }
}

/**
  * @brief  清除数码管显示
  */
void Nixie_Clear(void)
{
    unsigned char i;
    for (i = 0; i < 8; i++)
    {
        Nixie_Buffer[i] = 17; // 设置为熄灭
    }
    Nixie_UpdateFlag = 1; // 标记需要更新显示
}

/**
  * @brief  设置数码管亮度
  * @param  brightness 亮度等级，使用NIXIE_BRIGHTNESS_LEVEL_1到NIXIE_BRIGHTNESS_LEVEL_5
  */
void Nixie_SetBrightness(unsigned char brightness)
{
    // 验证亮度值是否在有效范围内
    if (brightness >= NIXIE_BRIGHTNESS_LEVEL_1 && brightness <= NIXIE_BRIGHTNESS_LEVEL_5)
    {
        Nixie_Brightness = brightness;
        Nixie_UpdateFlag = 1; // 标记需要更新显示
    }
}

/**
  * @brief  设置数码管刷新频率
  * @param  rate 刷新频率，范围：30~60Hz
  */
void Nixie_SetRefreshRate(unsigned char rate)
{
    // 验证刷新频率是否在有效范围内
    if (rate >= 30 && rate <= 60)
    {
        Nixie_RefreshRate = rate;
        // 计算刷新间隔 (ms)
        Nixie_RefreshInterval = 1000 / rate;
        Nixie_UpdateFlag = 1; // 标记需要更新显示
    }
}

/**
  * @brief  检查是否需要更新数码管
  * @retval 1=需要更新，0=不需要更新
  */
unsigned char Nixie_NeedsUpdate(void)
{
    // 检查是否有更新标志
    if (Nixie_UpdateFlag)
    {
        return 1;
    }
    
    // 检查状态是否发生变化
    if (Nixie_CheckStateChange())
    {
        return 1;
    }
    
    return 0;
}