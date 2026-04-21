/*
 * fun.c
 *
 *  Created on: May 6, 2025
 *      Author: 14852
 */
// 设置电机方向和速度
#include <fun.h>
#define FORWARD 0         //正转
#define BACKWARD 1        //反转
#define BRAKE 2           //不转
// 第一个轮子

void Motor1_Set(int direction,  uint16_t speed){
    switch(direction) {
        case FORWARD:
            GPIOA->ODR |= GPIO_PIN_4;     // AIN1=1
            GPIOA->ODR &= ~GPIO_PIN_5;    // AIN2=0
//            HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET);
//            HAL_GPIO_WritePin(GPIOA,GPIO_PIN_5,GPIO_PIN_RESET); 上方为寄存器，注释为库函数
            break;
        case BACKWARD:
            GPIOA->ODR &= ~GPIO_PIN_4;    // AIN1=0
            GPIOA->ODR |= GPIO_PIN_5;     // AIN2=1
//            HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_RESET);
//            HAL_GPIO_WritePin(GPIOA,GPIO_PIN_5,GPIO_PIN_SET);
            break;
        case BRAKE:
            GPIOA->ODR &= ~(GPIO_PIN_4 | GPIO_PIN_5); // AIN1=0, AIN2=0
//            HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4 &amp;&amp; GPIO_PIN_5,GPIO_PIN_RESET);
            break;
    }
    TIM2->CCR1 = speed;
}



// 第二个轮子
void Motor2_Set(int direction, uint16_t speed) {
    switch(direction) {
        case FORWARD:
            GPIOA->ODR |= GPIO_PIN_6;     // AIN1=1
            GPIOA->ODR &= ~GPIO_PIN_7;    // AIN2=0
//            HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_SET);
//            HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,GPIO_PIN_RESET); 上方为寄存器，注释为库函数
            break;
        case BACKWARD:
            GPIOA->ODR &= ~GPIO_PIN_6;    // AIN1=0
            GPIOA->ODR |= GPIO_PIN_7;     // AIN2=1
//            HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,GPIO_PIN_RESET);
//            HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_SET);
            break;
        case BRAKE:
            GPIOA->ODR &= ~(GPIO_PIN_6 | GPIO_PIN_7); // AIN1=0, AIN2=0
//            HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6 &amp;&amp; GPIO_PIN_7,GPIO_PIN_RESET);
            break;
    }
    TIM2->CCR2 = speed;
}


// 第三个轮子
void Motor3_Set(int direction, uint16_t speed) {
    switch(direction) {
        case FORWARD:
            GPIOB->ODR |= GPIO_PIN_1;     // AIN1=1
            GPIOB->ODR &= ~GPIO_PIN_2;    // AIN2=0
//            HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_SET);
//            HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,GPIO_PIN_RESET); 上方为寄存器，注释为库函数
            break;
        case BACKWARD:
            GPIOB->ODR &= ~GPIO_PIN_1;    // AIN1=0
            GPIOB->ODR |= GPIO_PIN_2;     // AIN2=1
//            HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,GPIO_PIN_RESET);
//            HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_SET);
            break;
        case BRAKE:
            GPIOB->ODR &= ~(GPIO_PIN_1 | GPIO_PIN_2); // AIN1=0, AIN2=0
//            HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1 &amp;&amp; GPIO_PIN_2,GPIO_PIN_RESET);
            break;
    }
    TIM2->CCR3 = speed;
}



// 第四个轮子
void Motor4_Set(int direction, uint16_t speed) {
    switch(direction) {
        case FORWARD:
            GPIOB->ODR |= GPIO_PIN_12;     // AIN1=1
            GPIOB->ODR = ~GPIO_PIN_13;    // AIN2=0
//            HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_SET);
//            HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_RESET); 上方为寄存器，注释为库函数
            break;
        case BACKWARD:
            GPIOB->ODR= ~GPIO_PIN_12;    // AIN1=0
            GPIOB->ODR |= GPIO_PIN_13;     // AIN2=1
//            HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_RESET);
//            HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_SET);
            break;
        case BRAKE:
            GPIOB->ODR = ~(GPIO_PIN_12 | GPIO_PIN_13); // AIN1=0, AIN2=0
//            HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12 &amp;&amp; GPIO_PIN_13,GPIO_PIN_RESET);
            break;
    }
    TIM2->CCR4 = speed;
}
/**
  * @brief  控制小车运动
  * @param  direction: 运动方向（CAR_FORWARD/CAR_BACKWARD/CAR_LEFT/CAR_RIGHT）
  * @param  speed: 速度值（0~100）
  */
// 运动方向宏定义
#define CAR_FORWARD   0  // 前进
#define CAR_BACKWARD  1  // 后退
#define CAR_LEFT      2  // 原地左转
#define CAR_RIGHT     3  // 原地右转
#define CAR_BRAKE     4  // 刹车
void Car_Move(int direction, uint16_t speed) {
    switch(direction) {
        // 前进：所有电机正转
        case CAR_FORWARD:
            Motor1_Set(FORWARD, speed);  // 左前轮正转
            Motor2_Set(FORWARD, speed);  // 右前轮正转
            Motor3_Set(FORWARD, speed);  // 左后轮正转
            Motor4_Set(FORWARD, speed);  // 右后轮正转
            break;

        // 后退：所有电机反转
        case CAR_BACKWARD:
            Motor1_Set(BACKWARD, speed); // 左前轮反转
            Motor2_Set(BACKWARD, speed); // 右前轮反转
            Motor3_Set(BACKWARD, speed); // 左后轮反转
            Motor4_Set(BACKWARD, speed); // 右后轮反转
            break;

        // 左转：左侧反转，右侧正转（原地左旋）
        case CAR_LEFT:
            Motor1_Set(BACKWARD, speed); // 左前轮反转
            Motor2_Set(FORWARD, speed);  // 右前轮正转
            Motor3_Set(BACKWARD, speed); // 左后轮反转
            Motor4_Set(FORWARD, speed);  // 右后轮正转
            break;

        // 右转：右侧反转，左侧正转（原地右旋）
        case CAR_RIGHT:
            Motor1_Set(FORWARD, speed);  // 左前轮正转
            Motor2_Set(BACKWARD, speed); // 右前轮反转
            Motor3_Set(FORWARD, speed);  // 左后轮正转
            Motor4_Set(BACKWARD, speed); // 右后轮反转
            break;

        // 刹车：所有电机停止
        case CAR_BRAKE:
            Motor1_Set(BRAKE, 0);  // 左前轮刹车
            Motor2_Set(BRAKE, 0);  // 右前轮刹车
            Motor3_Set(BRAKE, 0);  // 左后轮刹车
            Motor4_Set(BRAKE, 0);  // 右后轮刹车
            break;

    }
}
