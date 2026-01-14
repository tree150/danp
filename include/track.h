#ifndef TRACK_H
#define TRACK_H

#include "STC89C5xRC.H"

// 红外循迹传感器引脚定义
#define TRACK_LEFT P33
#define TRACK_RIGHT P34

// 函数声明
unsigned char Track_Detect();
void Track_Line();

#endif