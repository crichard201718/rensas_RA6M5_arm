///*
// * hal_systick.c
// *
// *  Created on: 2023年3月28日
// *      Author: slhuan
// */

//#include "hal_systick.h"

//static __IO uint32_t dwTick;

//fsp_err_t SystickInit(void)
//{
//	/* 获取处理器时钟uwSysclk */
//    uint32_t uwSysclk = R_BSP_SourceClockHzGet(FSP_PRIV_CLOCK_PLL);
//    /* 技术周期为uwSysclk/1000 */
//    if(SysTick_Config(uwSysclk/1000) != 0)
//    {
//        return FSP_ERR_ASSERTION;
//    }

//    /* Return function status */
//    return FSP_SUCCESS;
//}

//void SysTick_Handler(void);
//void SysTick_Handler(void)
//{
//    dwTick += 1;
//}

//void HAL_Delay(uint32_t dwTime)
//{
//    uint32_t dwStart = dwTick;
//    uint32_t dwWait = dwTime;

//    /* Add a freq to guarantee minimum wait */
//    if (dwWait < HAL_MAX_DELAY)
//    {
//        dwWait += (uint32_t)(1);
//    }

//    while((dwTick - dwStart) < dwWait)
//    {
//    }
//}

//uint32_t HAL_GetTick(void)
//{
//	return dwTick;
//}

#include "hal_systick.h"
#include "FreeRTOS.h"  // 引入FreeRTOS头文件
#include "task.h"

// 不再需要自定义dwTick，直接用FreeRTOS的系统Tick
// static __IO uint32_t dwTick;

/**
 * @brief  初始化SysTick（复用FreeRTOS的配置，无需重复初始化）
 * @note   FreeRTOS的port.c中已调用vPortSetupTimerInterrupt()配置SysTick
 */
fsp_err_t SystickInit(void)
{
    // FreeRTOS启动后会自动配置SysTick为1ms周期（由configTICK_RATE_HZ=1000决定）
    // 此处无需重复调用SysTick_Config()，避免覆盖FreeRTOS的配置
    return FSP_SUCCESS;
}

/**
 * @brief  延时函数（基于FreeRTOS的Tick，兼容FreeRTOS调度）
 * @param  dwTime: 延时时间（ms）
 * @note   替代原有的HAL_Delay，避免阻塞FreeRTOS调度
 */
void HAL_Delay(uint32_t dwTime)
{
    if (dwTime == 0) return;

    // 方案A：如果在任务中调用，用FreeRTOS的延时（推荐，不阻塞调度）
    if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
    {
        vTaskDelay(pdMS_TO_TICKS(dwTime));
    }
    // 方案B：如果在中断/调度器未启动时调用，用忙等（仅应急）
    else
    {
        uint32_t dwStart = xTaskGetTickCount();
        while ((xTaskGetTickCount() - dwStart) < dwTime)
        {
            __NOP();
        }
    }
}

/**
 * @brief  获取系统Tick（ms）
 * @note   直接复用FreeRTOS的全局Tick
 */
uint32_t HAL_GetTick(void)
{
    // xTaskGetTickCount()返回FreeRTOS的Tick数（默认1ms=1Tick）
    return xTaskGetTickCount();
}

// 注：删除你原来的SysTick_Handler()，改用port.c中的版本
