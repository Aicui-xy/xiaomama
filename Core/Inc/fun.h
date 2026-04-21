/*
 * fun.h
 *
 *  Created on: May 6, 2025
 *      Author: 14852
 */

#ifndef SRC_FUN_H_
#define SRC_FUN_H_

#include "main.h"

// 添加方向宏定义
#define CAR_FORWARD   0
#define CAR_BACKWARD  1
#define CAR_LEFT      2
#define CAR_RIGHT     3
#define CAR_BRAKE     4  // 添加刹车宏定义

void Motor1_Set(int direction, uint16_t speed);
void Motor2_Set(int direction, uint16_t speed);
void Motor3_Set(int direction, uint16_t speed);
void Motor4_Set(int direction, uint16_t speed);

void Car_Move(int direction, uint16_t speed);

#endif /* SRC_FUN_H_ */
