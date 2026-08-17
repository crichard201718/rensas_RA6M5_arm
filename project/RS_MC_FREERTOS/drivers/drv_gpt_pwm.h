/*
 * drv_gpt_pwm.h
 *
 *  Created on: 2023年4月23日
 *      Author: slhuan
 */

#ifndef DRV_GPT_PWM_H_
#define DRV_GPT_PWM_H_

#include "hal_data.h"
void GptPWMDrvInit(void);
//tim0
void GptPWM0Stop(void);
void GptPWM0Start(void);
void GptPWM0SetDutyCycle(uint32_t cycle);
void PWM0_Output(uint32_t pwm_num);
void TIM0_Modify_Param(uint32_t frequency);
int32_t getDstSpeed0(int32_t dstSpd, float inc, float dec, float degrees);
uint32_t intAbs(int32_t value);
//tim1
void GptPWM1Stop(void);
void GptPWM1Start(void);
void GptPWM1SetDutyCycle(uint32_t cycle);
void PWM1_Servo270_SetAngle(uint16_t angle);
//tim2
void GptPWM2Stop(void);
void GptPWM2Start(void);
void GptPWM2SetDutyCycle(uint32_t cycle);
void PWM2_Servo270_SetAngle(uint16_t angle);
//tim3
void GptPWM3Stop(void);
void GptPWM3Start(void);
void GptPWM3SetDutyCycle(uint32_t cycle);
void PWM3_Output(uint32_t pwm_num);
void TIM3_Modify_Param(uint32_t frequency);
int32_t getDstSpeed3(int32_t dstSpd, float inc, float dec);
//tim4
void GptPWM4Stop(void);
void GptPWM4Start(void);
void GptPWM4SetDutyCycle(uint32_t cycle);
void PWM4_Servo270_SetAngle(uint16_t angle);
#endif /* DRV_GPT_PWM_H_ */
