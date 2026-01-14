#ifndef INFRARED_H
#define INFRARED_H

#include "STC89C5xRC.H"

// 红外避障传感器引脚定义
#define IR_LEFT P30
#define IR_MIDDLE P31
#define IR_RIGHT P32

// 函数声明
unsigned char Infrared_Detect();
void Avoid_Obstacle();

#endif