#include "pwm_thread3.h"
#include "drv_gpt_pwm.h"
#include "drv_uart.h"
#include <stdio.h>
#include "app.h"
//计数值：100000
//0.001中断
/* pwm_thread3 entry function */
/* pvParameters contains TaskHandle_t */
extern uint32_t runFrequency3;
extern uint8_t moveDone3;
static uint8_t motor_dir3 = 0;
uint8_t enable_motor3 = 1;
//float degrees_3 = 12800;

//int32_t dstFrequency3 = 42000;
int32_t inc3 = 200;
int32_t dec3 = 160;
int32_t runCnt3;

static int CurAngle3 = 90;
static int SetAngle3 = 0;

uint8_t M3 = 0;

extern float b_t2;
void Motor3_SetAngle(int angle);
void pwm_thread3_entry(void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);
	GptPWMDrvInit();
	static bool Init_flag3 = 0;
    /* TODO: add your own code here */
    while(1)
    {
		//		GptPWM0Start();
//		g_ioport.p_api->pinWrite(g_ioport.p_ctrl, BSP_IO_PORT_06_PIN_05, 1);
//		g_ioport.p_api->pinWrite(g_ioport.p_ctrl, BSP_IO_PORT_05_PIN_01, 0); 
//		b_t1 = 30;
		if(Init_flag3 == 0)
		{
			Motor3_SetAngle(b_t2);
//			Motor3_SetAngle(60);
//			Init_flag3 = 1;
//			enable_motor3 = 1;
		}
//		if(Init_flag3 == 1)
//		{
////			Motor3_SetAngle((int)b_t1);
//			Motor3_SetAngle(120);
//		}
		
        vTaskDelay(10);
    }
}

void Motor3_SetAngle(int angle)
{
//	SetAngle3 = angle - CurAngle3;
//	CurAngle3 += SetAngle3;
	bool motor_initflag = 0;
//	if(SetAngle3<0)
//	{
//		SetAngle3 = -SetAngle3;
//		motor_dir3 = 1;
//	}
//	else motor_dir3 = 0;
//	g_ioport.p_api->pinWrite(g_ioport.p_ctrl, BSP_IO_PORT_05_PIN_01, !motor_dir3);
	
	int delta = angle - CurAngle3;

    if(delta == 0)
    {
        return;
    }

    // 设置方向
    if(delta < 0)
    {
        motor_dir3 = 1;
        delta = -delta;
    }
    else
    {
        motor_dir3 = 0;
    }
	g_ioport.p_api->pinWrite(g_ioport.p_ctrl, BSP_IO_PORT_05_PIN_01, !motor_dir3);
	
	if(1 == enable_motor3)
	{
//		PWM0_Output(3200 * SetAngle0/360.0f);
		enable_motor3 = 0;
		// 测试重复定位精度
//		runFrequency0 = 1000;
		while(1)
		{
			if(motor_initflag == 0)
			{
				motor_initflag = 1;
				runFrequency3 = 1000;
				TIM3_Modify_Param(runFrequency3);
			}
			PWM3_Output(3200 * delta/360.0f * 17);
//			PWM3_Output(3200 * delta/360.0f);
			runCnt3++;
//			if(test_flag == 1)
//			{
//				test_flag = 0;
//				printf("PULCNT:%d\r\n",Pulse_Cnt0);
//				printf("EXPCNT:%d\r\n",Pulse_exp_Cnt0);
//				printf("DSTSPD:%d\r\n",dstFrequency0);
//			}
			// 速度动态规划
			// 根据目标脉冲数和当前脉冲数，做速度动态规划
//			runFrequency0 = getDstSpeed0(dstFrequency0, inc0, dec0);
//			runFrequency0 = 1000;
			if(moveDone3)
			{
				moveDone3 = 0;
				M3 = 1;
				break;
			}
		}
		CurAngle3 = angle;
	}
}
