/*
 * drv_gpt_pwm.c
 *
 *  Created on: 2023年4月23日
 *      Author: slhuan
 */

#include "drv_gpt_pwm.h"
#include "drv_uart.h"
#include <stdio.h>

static timer_info_t gTimerInfo;
//static uint32_t gPeriod;
//static uint32_t gStep;
//static volatile uint32_t gPulse = 0;
//static volatile bool gDir = false;
#define TIMER0_PERIOD 100000
#define TIMER1_PERIOD 2000000
#define TIMER2_PERIOD 2000000
#define TIMER3_PERIOD 100000
#define TIMER4_PERIOD 62500

////62496
//pwm0步进电机驱动程序
////
uint32_t Pulse_Cnt0=0;
uint32_t Pulse_exp_Cnt0=0;
uint32_t runFrequency0 = 1000;

int32_t deltaInc0 = 20;
uint32_t frequencyValue0 = 0;

uint8_t moveDone0 = 0;
uint32_t mCurPos0 = 0;
////
//pwm3步进电机驱动程序
////
uint32_t Pulse_Cnt3=0;
uint32_t Pulse_exp_Cnt3=0;
uint32_t runFrequency3 = 0;

int32_t deltaInc3 = 20;
uint32_t frequencyValue3 = 0;

uint8_t moveDone3 = 0;
uint32_t mCurPos3 = 0;
//motor
//uint8_t motor_dir0 = 1;
//uint8_t enable_motor0 = 1;
float degrees0 = 12800;

#define SPEED_MAX 32000
#define SPEED_MIN	1000

int32_t pos1Cnt0 = 16000;
int32_t pos2Cnt0 = 0;

int32_t pos1Cnt3 = 16000;
int32_t pos2Cnt3 = 0;

int32_t getDstSpeed0(int32_t dstSpd, float inc, float dec, float degrees)
{
	uint32_t curPos;
	
	curPos = mCurPos0;
	
	
	int32_t pos1, pos2;	// 加速截至点，和减速截至点
	
	pos2Cnt0 = 3200 * degrees/360.0f - pos1Cnt0;
	pos1 = pos1Cnt0;
	pos2 = pos2Cnt0;
	
	int32_t spd = runFrequency0;
	
	if(curPos < pos1) { 	// 加速阶段
		spd += inc;
		
		if(spd > dstSpd) spd = dstSpd;
	} else if(curPos > pos2) {
		spd -= dec;
		
		if(spd < SPEED_MIN) spd = SPEED_MIN;
	} else {
		spd = dstSpd;
	}
	
	return spd;
}

int32_t getDstSpeed3(int32_t dstSpd, float inc, float dec)
{
	uint32_t curPos;
	
	curPos = mCurPos3;
	
	
	int32_t pos1, pos2;	// 加速截至点，和减速截至点
	
	pos2Cnt3 = 3200 * degrees0/360.0f - pos1Cnt3;
	pos1 = pos1Cnt3;
	pos2 = pos2Cnt3;
	
	int32_t spd = runFrequency3;
	
	if(curPos < pos1) { 	// 加速阶段
		spd += inc;
		
		if(spd > dstSpd) spd = dstSpd;
	} else if(curPos > pos2) {
		spd -= dec;
		
		if(spd < SPEED_MIN) spd = SPEED_MIN;
	} else {
		spd = dstSpd;
	}
	
	return spd;
}

void GptPWMDrvInit(void)
{
	////////////////////////////////////////////////////////////////
	//tim0
	////////////////////////////////////////////////////////////////
    fsp_err_t err = g_timer0.p_api->open(g_timer0.p_ctrl, g_timer0.p_cfg);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);

    err = g_timer0.p_api->infoGet(g_timer0.p_ctrl, &gTimerInfo);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
//    gPeriod = gTimerInfo.period_counts;
//    gStep = gPeriod/1500;
    
    err = g_timer0.p_api->start(g_timer0.p_ctrl);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	err = g_timer0.p_api->stop(g_timer0.p_ctrl);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	////////////////////////////////////////////////////////////////
	//tim1
	////////////////////////////////////////////////////////////////
	err = g_timer1.p_api->open(g_timer1.p_ctrl, g_timer1.p_cfg);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);

    err = g_timer1.p_api->infoGet(g_timer1.p_ctrl, &gTimerInfo);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
//    gPeriod = gTimerInfo.period_counts;
//    gStep = gPeriod/1500;
    
    err = g_timer1.p_api->start(g_timer1.p_ctrl);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	err = g_timer1.p_api->stop(g_timer1.p_ctrl);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	////////////////////////////////////////////////////////////////
	//tim2
	////////////////////////////////////////////////////////////////
	err = g_timer2.p_api->open(g_timer2.p_ctrl, g_timer2.p_cfg);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);

    err = g_timer2.p_api->infoGet(g_timer2.p_ctrl, &gTimerInfo);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
//    gPeriod = gTimerInfo.period_counts;
//    gStep = gPeriod/1500;
    
    err = g_timer2.p_api->start(g_timer2.p_ctrl);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	err = g_timer2.p_api->stop(g_timer2.p_ctrl);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	////////////////////////////////////////////////////////////////
	//tim3
	////////////////////////////////////////////////////////////////
	err = g_timer3.p_api->open(g_timer3.p_ctrl, g_timer3.p_cfg);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);

    err = g_timer3.p_api->infoGet(g_timer3.p_ctrl, &gTimerInfo);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
//    gPeriod = gTimerInfo.period_counts;
//    gStep = gPeriod/1500;
    
    err = g_timer3.p_api->start(g_timer3.p_ctrl);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	err = g_timer3.p_api->stop(g_timer3.p_ctrl);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	////////////////////////////////////////////////////////////////
	//tim4
	////////////////////////////////////////////////////////////////
	err = g_timer4.p_api->open(g_timer4.p_ctrl, g_timer4.p_cfg);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);

    err = g_timer4.p_api->infoGet(g_timer4.p_ctrl, &gTimerInfo);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
//    gPeriod = gTimerInfo.period_counts;
//    gStep = gPeriod/1500;
    
    err = g_timer4.p_api->start(g_timer4.p_ctrl);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	err = g_timer4.p_api->stop(g_timer4.p_ctrl);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}


/////////////////////////////////////////////////////////////////////////
//tim0  P512
/////////////////////////////////////////////////////////////////////////
void GptPWM0Stop(void)
{
	fsp_err_t err = g_timer0.p_api->stop(g_timer0.p_ctrl);
//	g_timer0.p_api->reset(g_timer0.p_ctrl);
//	g_timer0.p_api->disable(g_timer0.p_ctrl);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
//	R_GPT0->GTIOR = 0;
}

void GptPWM0Start(void)
{
//	R_GPT0->GTIOR = 0x00000110; // 你的初始值
	fsp_err_t err = g_timer0.p_api->start(g_timer0.p_ctrl);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

void GptPWM0SetDutyCycle(uint32_t cycle)
{
	fsp_err_t err = g_timer0.p_api->dutyCycleSet(g_timer0.p_ctrl, cycle, GPT_IO_PIN_GTIOCA);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}
/////////////////////////////////////////////////////////////////////////
//tim1  P109
/////////////////////////////////////////////////////////////////////////
void GptPWM1Stop(void)
{
	fsp_err_t err = g_timer1.p_api->stop(g_timer1.p_ctrl);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

void GptPWM1Start(void)
{
	fsp_err_t err = g_timer1.p_api->start(g_timer1.p_ctrl);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

void GptPWM1SetDutyCycle(uint32_t cycle)
{
	fsp_err_t err = g_timer1.p_api->dutyCycleSet(g_timer1.p_ctrl, cycle, GPT_IO_PIN_GTIOCA);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

/////////////////////////////////////////////////////////////////////////
//tim2  P113
/////////////////////////////////////////////////////////////////////////
void GptPWM2Stop(void)
{
	fsp_err_t err = g_timer2.p_api->stop(g_timer2.p_ctrl);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

void GptPWM2Start(void)
{
	fsp_err_t err = g_timer2.p_api->start(g_timer2.p_ctrl);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

void GptPWM2SetDutyCycle(uint32_t cycle)
{
	fsp_err_t err = g_timer2.p_api->dutyCycleSet(g_timer2.p_ctrl, cycle, GPT_IO_PIN_GTIOCA);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}
/////////////////////////////////////////////////////////////////////////
//tim3  P111
/////////////////////////////////////////////////////////////////////////
void GptPWM3Stop(void)
{
	fsp_err_t err = g_timer3.p_api->stop(g_timer3.p_ctrl);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

void GptPWM3Start(void)
{
	fsp_err_t err = g_timer3.p_api->start(g_timer3.p_ctrl);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

void GptPWM3SetDutyCycle(uint32_t cycle)
{
	fsp_err_t err = g_timer3.p_api->dutyCycleSet(g_timer3.p_ctrl, cycle, GPT_IO_PIN_GTIOCA);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

/////////////////////////////////////////////////////////////////////////
//tim4  P115
/////////////////////////////////////////////////////////////////////////
void GptPWM4Stop(void)
{
	fsp_err_t err = g_timer4.p_api->stop(g_timer4.p_ctrl);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

void GptPWM4Start(void)
{
	fsp_err_t err = g_timer4.p_api->start(g_timer4.p_ctrl);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

void GptPWM4SetDutyCycle(uint32_t cycle)
{
	fsp_err_t err = g_timer4.p_api->dutyCycleSet(g_timer4.p_ctrl, cycle, GPT_IO_PIN_GTIOCA);
	if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

/**
 * @brief 270°舵机角度转PWM计数值并设置
 * @param angle 目标角度（0~270°），超出范围自动限制
 */
void PWM1_Servo270_SetAngle(uint16_t angle)
{
    // 1. 角度边界保护（0°~270°）
    if (angle > 270)
    {
        angle = 270;
        printf("Warning: Angle out of range! Clamped to 270°.\r\n");
    }

    // 2. 270°舵机占空比换算：0°=2.5%  270°=12.5%
    float duty_ratio = 2.5f + (angle / 270.0f) * 10.0f;
    
    // 3. 占空比 → 计数值（核心公式）
    uint32_t cycle = (uint32_t)(TIMER1_PERIOD * duty_ratio / 100.0f);
    
    // 4. 调用函数设置PWM
    GptPWM1SetDutyCycle(cycle);
    
//    // 可选：打印调试信息，确认换算结果
//    printf("Angle1:%d,Duty:%.2f%%,Cycle:%d\r\n", angle, duty_ratio, cycle);
}

/**
 * @brief 270°舵机角度转PWM计数值并设置
 * @param angle 目标角度（0~270°），超出范围自动限制
 */
void PWM2_Servo270_SetAngle(uint16_t angle)
{
    // 1. 角度边界保护（0°~270°）
    if (angle > 270)
    {
        angle = 270;
        printf("Warning: Angle out of range! Clamped to 270°.\r\n");
    }

    // 2. 270°舵机占空比换算：0°=2.5%  270°=12.5%
    float duty_ratio = 2.5f + (angle / 270.0f) * 10.0f;
    
    // 3. 占空比 → 计数值（核心公式）
    uint32_t cycle = (uint32_t)(TIMER2_PERIOD * duty_ratio / 100.0f);
    
    // 4. 调用函数设置PWM
    GptPWM2SetDutyCycle(cycle);
    
//    // 可选：打印调试信息，确认换算结果
//    printf("Angle2:%d,Duty:%.2f%%,Cycle:%d\r\n", angle, duty_ratio, cycle);
}

/**
 * @brief 270°舵机角度转PWM计数值并设置
 * @param angle 目标角度（0~270°），超出范围自动限制
 */
void PWM4_Servo270_SetAngle(uint16_t angle)
{
    // 1. 角度边界保护（0°~270°）
    if (angle > 270)
    {
        angle = 270;
        printf("Warning: Angle out of range! Clamped to 270°.\r\n");
    }

    // 2. 270°舵机占空比换算：0°=2.5%  270°=12.5%
    float duty_ratio = 2.5f + (angle / 180.0f) * 10.0f;
    
    // 3. 占空比 → 计数值（核心公式）
    uint32_t cycle = (uint32_t)(TIMER4_PERIOD * duty_ratio / 100.0f);
    
    // 4. 调用函数设置PWM
    GptPWM4SetDutyCycle(cycle);
    
//    // 可选：打印调试信息，确认换算结果
//    printf("Angle4:%d,Duty:%.2f%%,Cycle:%d\r\n", angle, duty_ratio, cycle);
}
////
//pwm0步进电机驱动程序
////
void PWM0_Output(uint32_t pwm_num)
{
	GptPWM0Start();
	Pulse_exp_Cnt0=pwm_num;
}

void TIM0_Modify_Param(uint32_t frequency)
{
	uint32_t temp_arr = 100000000/frequency-1;
	g_timer0.p_api->periodSet(&g_timer0_ctrl, temp_arr);
	g_timer0.p_api->dutyCycleSet(&g_timer0_ctrl, temp_arr>>1, GPT_IO_PIN_GTIOCA);
//	R_GPT_PeriodSet(&g_timer0_ctrl, temp_arr);
//	R_GPT_DutyCycleSet(&g_timer0_ctrl, 1500, GPT_IO_PIN_GTIOCA);
}

uint32_t intAbs(int32_t value)
{
	if(value < 0) return (uint32_t)-value;
	else
        return (uint32_t)value;
}
bool test_flag = 0;
void gpt_timer0_callback(timer_callback_args_t *p_args)
{
    if(p_args->event == TIMER_EVENT_CYCLE_END)
    {
		
		Pulse_Cnt0++;
		test_flag = 1;
		mCurPos0 = Pulse_Cnt0;
		if(Pulse_Cnt0==Pulse_exp_Cnt0)
		{
//			g_uart7.p_api->write(g_uart7.p_ctrl, (uint8_t*)"12416724\r\n", (uint32_t)8);
			GptPWM0Stop();
//			printf("Done");
			
			Pulse_Cnt0 = 0;
			mCurPos0 = Pulse_Cnt0;
			moveDone0 = 1;
		}
    }
}

void gpt_timer1_callback(timer_callback_args_t *p_args)
{
    if(p_args->event == TIMER_EVENT_CYCLE_END)
    {
//        if(gDir)
//            gPulse -= gStep;
//        else
//            gPulse += gStep;
//        if(gPulse <= 0)
//            gDir = false;
//        else if(gPulse >= gPeriod)
//            gDir = true;
//        fsp_err_t err = g_timer0.p_api->dutyCycleSet(g_timer0.p_ctrl, gPulse, GPT_IO_PIN_GTIOCA);
//        if(FSP_SUCCESS != err)
//            printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
    }
}

void gpt_timer2_callback(timer_callback_args_t *p_args)
{
    if(p_args->event == TIMER_EVENT_CYCLE_END)
    {
//        if(gDir)
//            gPulse -= gStep;
//        else
//            gPulse += gStep;
//        if(gPulse <= 0)
//            gDir = false;
//        else if(gPulse >= gPeriod)
//            gDir = true;
//        fsp_err_t err = g_timer0.p_api->dutyCycleSet(g_timer0.p_ctrl, gPulse, GPT_IO_PIN_GTIOCA);
//        if(FSP_SUCCESS != err)
//            printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
    }
}
////
//pwm3步进电机驱动程序
////

void PWM3_Output(uint32_t pwm_num)
{
	GptPWM3Start();
	Pulse_exp_Cnt3=pwm_num;
}

void TIM3_Modify_Param(uint32_t frequency)
{
	uint32_t temp_arr = 100000000/frequency-1;
	g_timer3.p_api->periodSet(&g_timer3_ctrl, temp_arr);
	g_timer3.p_api->dutyCycleSet(&g_timer3_ctrl, temp_arr>>1, GPT_IO_PIN_GTIOCA);
//	R_GPT_PeriodSet(&g_timer0_ctrl, temp_arr);
//	R_GPT_DutyCycleSet(&g_timer0_ctrl, 1500, GPT_IO_PIN_GTIOCA);
}


void gpt_timer3_callback(timer_callback_args_t *p_args)
{
    if(p_args->event == TIMER_EVENT_CYCLE_END)
    {
//        if(gDir)
//            gPulse -= gStep;
//        else
//            gPulse += gStep;
//        if(gPulse <= 0)
//            gDir = false;
//        else if(gPulse >= gPeriod)
//            gDir = true;
//        fsp_err_t err = g_timer0.p_api->dutyCycleSet(g_timer0.p_ctrl, gPulse, GPT_IO_PIN_GTIOCA);
//        if(FSP_SUCCESS != err)
//            printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
//		TIM3_Modify_Param(runFrequency3);
		Pulse_Cnt3++;
//		test_flag = 1;
		mCurPos3 = Pulse_Cnt3;
//		printf("%d",Pulse_Cnt0);
		if(Pulse_Cnt3==Pulse_exp_Cnt3)
		{
//			printf("Done");
			GptPWM3Stop();
			Pulse_Cnt3=0;
			mCurPos3 = Pulse_Cnt3;
			moveDone3 = 1;
		}
    }
}

void gpt_timer4_callback(timer_callback_args_t *p_args)
{
    if(p_args->event == TIMER_EVENT_CYCLE_END)
    {
//        if(gDir)
//            gPulse -= gStep;
//        else
//            gPulse += gStep;
//        if(gPulse <= 0)
//            gDir = false;
//        else if(gPulse >= gPeriod)
//            gDir = true;
//        fsp_err_t err = g_timer0.p_api->dutyCycleSet(g_timer0.p_ctrl, gPulse, GPT_IO_PIN_GTIOCA);
//        if(FSP_SUCCESS != err)
//            printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
    }
}
