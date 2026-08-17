#ifndef __ENCODERMOTOR_H_
#define __ENCODERMOTOR_H_

#include "hal_data.h"
//#include "app.h"
#include <stdio.h>
#include "drv_uart.h"
typedef struct {
    uint32_t pwm_timer;        // PWM定时器通道
    uint32_t encoder_timer;     // 编码器定时器通道
    uint16_t ain1_pin;          // AIN1引脚
    uint16_t ain2_pin;          // AIN2引脚
    volatile int32_t speed;      // 当前速度（编码器计数值）
    int32_t target_speed;        // 目标速度
} motor_t;


extern motor_t motor_a;
extern motor_t motor_b;
extern volatile int32_t encoder_a_count;//编码器A的计数器
//1正转，2反转，0表示停止
extern volatile int8_t encoder_a_direction;//编码器A的方向
extern volatile int32_t encoder_b_count;
extern volatile int8_t encoder_b_direction;
void MOTOR_Init(void);
void motor_set_direction(motor_t *motor, uint8_t direction);
void motor_set_pwm(motor_t *motor, uint8_t duty);
//static void uart7_wait_for_tx(void);

#endif

