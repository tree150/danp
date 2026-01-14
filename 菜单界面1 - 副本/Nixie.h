#ifndef __NIXIE_H__
#define __NIXIE_H__

// 亮度等级定义
#define NIXIE_BRIGHTNESS_LEVEL_1  0x1F  // 20%亮度
#define NIXIE_BRIGHTNESS_LEVEL_2  0x3F  // 40%亮度
#define NIXIE_BRIGHTNESS_LEVEL_3  0x7F  // 60%亮度
#define NIXIE_BRIGHTNESS_LEVEL_4  0xBF  // 80%亮度
#define NIXIE_BRIGHTNESS_LEVEL_5  0xFF  // 100%亮度

// 默认参数
#define NIXIE_DEFAULT_BRIGHTNESS  NIXIE_BRIGHTNESS_LEVEL_3
#define NIXIE_DEFAULT_REFRESH_RATE 40  // 默认40Hz刷新频率

/**
  * @brief  数码管显示初始化
  */
void Nixie_Init(void);

/**
  * @brief  设置数码管显示的数字
  * @param  Location 要显示的位置，范围：1~8
  * @param  Number 要显示的数字，范围：0~9, 10='-', 11='A', 12='b', 13='C', 14='d', 15='E', 16='F', 17=熄灭
  */
void Nixie_SetNumber(unsigned char Location, unsigned char Number);

/**
  * @brief  更新数码管显示（在定时器中断中调用）
  */
void Nixie_Update(void);

/**
  * @brief  清除数码管显示
  */
void Nixie_Clear(void);

/**
  * @brief  设置数码管亮度
  * @param  brightness 亮度等级，使用NIXIE_BRIGHTNESS_LEVEL_1到NIXIE_BRIGHTNESS_LEVEL_5
  */
void Nixie_SetBrightness(unsigned char brightness);

/**
  * @brief  设置数码管刷新频率
  * @param  rate 刷新频率，范围：30~60Hz
  */
void Nixie_SetRefreshRate(unsigned char rate);

/**
  * @brief  检查是否需要更新数码管
  * @retval 1=需要更新，0=不需要更新
  */
unsigned char Nixie_NeedsUpdate(void);

#endif