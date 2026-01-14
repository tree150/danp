#ifndef __KEY_H__
#define __KEY_H__

// 按键ID定义
typedef enum {
    KEY_ID_1 = 0,  // 从头开始模式（短按）
    KEY_ID_2 = 1,  // 继续开始模式（短按）
    KEY_ID_3 = 2,  // 暂停/继续（短按）
    KEY_ID_4 = 3   // 返回（短按）
} KeyID;

// 按键事件类型
typedef enum {
    KEY_EVENT_NONE = 0,      // 无事件
    KEY_EVENT_SHORT_PRESS    // 短按
} KeyEventType;

// 按键初始化函数
void Key_Init(void);

// 按键扫描函数（非阻塞）
void Key_Scan(void);

// 获取按键事件
// 返回值：按键事件类型
KeyEventType Key_GetEvent(KeyID key_id);

// 原始按键函数（保持向后兼容）
// 返回值：0-无按键按下，1-按键1按下，2-按键2按下，3-按键3按下，4-按键4按下
unsigned char Key();

#endif