#include <STC89C5xRC.H>
#include "Key.h"

// 按键状态定义
#define KEY_STATE_IDLE      0   // 空闲状态
#define KEY_STATE_PRESS     1   // 按下状态
#define KEY_STATE_RELEASE   2   // 释放状态

// 按键消抖计数阈值
#define KEY_DEBOUNCE_COUNT  2   // 约22ms消抖（11.0592MHz晶振），增加可靠性

// 内部按键状态结构体
typedef struct {
    unsigned char state;          // 当前状态
    unsigned char debounce_count; // 消抖计数
    unsigned char pressed;        // 按键按下标志
    unsigned char event;          // 按键事件类型
} InternalKeyState;

// 按键状态变量
InternalKeyState key_states[4] = {
    {KEY_STATE_IDLE, 0, 0, KEY_EVENT_NONE},  // 按键1
    {KEY_STATE_IDLE, 0, 0, KEY_EVENT_NONE},  // 按键2
    {KEY_STATE_IDLE, 0, 0, KEY_EVENT_NONE},  // 按键3
    {KEY_STATE_IDLE, 0, 0, KEY_EVENT_NONE}   // 按键4
};

// 按键端口定义
sbit KEY_PIN_1=P3^1;
sbit KEY_PIN_2=P3^0;
sbit KEY_PIN_3=P3^2;
sbit KEY_PIN_4=P3^3;

/**
  * @brief  按键初始化函数
  */
void Key_Init(void)
{
    // 初始化按键状态
    unsigned char i;
    for(i = 0; i < 4; i++)
    {
        key_states[i].state = KEY_STATE_IDLE;
        key_states[i].debounce_count = 0;
        key_states[i].pressed = 0;
    }
}

/**
  * @brief  单个按键扫描函数
  * @param  key_id 按键ID
  * @param  pin_state 当前按键引脚状态
  */
static void Key_ScanSingle(KeyID key_id, unsigned char pin_state) {
    InternalKeyState *state = &key_states[key_id];
    
    switch(state->state) {
        case KEY_STATE_IDLE:
            state->event = KEY_EVENT_NONE;
            if(pin_state == 0) // 按键按下
            {
                state->debounce_count++;
                if(state->debounce_count >= KEY_DEBOUNCE_COUNT)
                {
                    state->state = KEY_STATE_PRESS;
                    state->pressed = 1;
                    state->debounce_count = 0; // 重置消抖计数
                }
            }
            else
            {
                state->debounce_count = 0;
            }
            break;
            
        case KEY_STATE_PRESS:
            if(pin_state == 1) // 按键释放，视为短按
            {
                state->event = KEY_EVENT_SHORT_PRESS;
                state->state = KEY_STATE_RELEASE;
                state->debounce_count = 0;
            }
            break;
            
        case KEY_STATE_RELEASE:
            state->event = KEY_EVENT_NONE;
            state->debounce_count++;
            if(state->debounce_count >= KEY_DEBOUNCE_COUNT)
            {
                state->state = KEY_STATE_IDLE;
                state->debounce_count = 0;
            }
            else if(pin_state == 0) // 按键再次按下
            {
                state->state = KEY_STATE_PRESS;
                state->pressed = 1;
                state->debounce_count = 0;
            }
            break;
    }
}

/**
  * @brief  按键扫描函数（非阻塞）
  */
void Key_Scan(void)
{
    // 扫描所有按键
    Key_ScanSingle(KEY_ID_1, KEY_PIN_1);
    Key_ScanSingle(KEY_ID_2, KEY_PIN_2);
    Key_ScanSingle(KEY_ID_3, KEY_PIN_3);
    Key_ScanSingle(KEY_ID_4, KEY_PIN_4);
}

/**
  * @brief  获取按键事件
  * @param  key_id 按键ID
  * @retval 按键事件类型
  */
KeyEventType Key_GetEvent(KeyID key_id)
{
    if(key_id >= 0 && key_id < 4)
    {
        return key_states[key_id].event;
    }
    return KEY_EVENT_NONE;
}



/**
  * @brief  原始按键函数（保持向后兼容）
  * @retval 按下按键的键码，范围：0~4，无按键按下时返回值为0
  */
unsigned char Key()
{
    unsigned char KeyNumber = 0;
    
    // 执行按键扫描
    Key_Scan();
    
    // 检查按键状态并清除按下标志
    if(key_states[0].pressed) {
        KeyNumber = 1;
        key_states[0].pressed = 0;
    }
    else if(key_states[1].pressed) {
        KeyNumber = 2;
        key_states[1].pressed = 0;
    }
    else if(key_states[2].pressed) {
        KeyNumber = 3;
        key_states[2].pressed = 0;
    }
    else if(key_states[3].pressed) {
        KeyNumber = 4;
        key_states[3].pressed = 0;
    }
    
    return KeyNumber;
}