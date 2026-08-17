/*
 * drv_gpt_pwm.c
 *
 *  Created on: 2023年4月23日
 *      Author: slhuan
 */

#include "drv_gpt_pwm.h"
#include <stdio.h>
#include "hal_systick.h"
static timer_info_t gTimerInfo;
static uint32_t gPeriod;
static uint32_t gStep;
//static volatile uint32_t gPulse = 0;
//static volatile bool gDir = false;

void GptPWMDrvInit(void)
{
    fsp_err_t err = g_timer6.p_api->open(g_timer6.p_ctrl, g_timer6.p_cfg);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);

    err = g_timer6.p_api->infoGet(g_timer6.p_ctrl, &gTimerInfo);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
    gPeriod = gTimerInfo.period_counts;
    gStep = gPeriod/1500;
    
    err = g_timer6.p_api->start(g_timer6.p_ctrl);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	err = g_timer6.p_api->dutyCycleSet(g_timer6.p_ctrl, 10000, GPT_IO_PIN_GTIOCA);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	HAL_Delay(5000);
	g_timer6.p_api->stop(g_timer6.p_ctrl);
}

void gpt_timer6_callback(timer_callback_args_t *p_args)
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
//        fsp_err_t err = g_timer6.p_api->dutyCycleSet(g_timer6.p_ctrl, gPulse, GPT_IO_PIN_GTIOCA);
//        if(FSP_SUCCESS != err)
//            printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
    }
}

