#include "pwm_thread0.h"
#include "drv_gpt_pwm.h"
#include "drv_uart.h"
#include <stdio.h>
#include "app.h"
/* pwm_thread0 entry function */
/* pvParameters contains TaskHandle_t */
//0,3motor
//计数值：100000
//0.001中断
extern uint32_t runFrequency0;
extern uint8_t moveDone0;
extern uint32_t Pulse_Cnt0;
extern uint32_t Pulse_exp_Cnt0;
static uint8_t motor_dir0 = 0;
uint8_t enable_motor0 = 1;
//float degrees_0 = 12800;

int32_t dstFrequency0 = 1000;
int32_t inc0 = 1;
int32_t dec0 = 1;
int32_t runCnt0;

uint8_t M0 = 0;

void Motor0_SetAngle(int angle);
static int CurAngle0 = 60;
//static int SetAngle0 = 0;

extern bool test_flag;

extern float b_t1;

void pwm_thread0_entry(void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);
	GptPWMDrvInit();
	static bool Init_flag0 = 0;
    /* TODO: add your own code here */
    while(1)
    {
//		g_ioport.p_api->pinWrite(g_ioport.p_ctrl, BSP_IO_PORT_05_PIN_00, 1);
		g_ioport.p_api->pinWrite(g_ioport.p_ctrl, BSP_IO_PORT_06_PIN_04, 1);
//		GptPWM0Start();
//		Datadistribution();
//		b_t2 = 90;
		if(Init_flag0 == 0)
		{
//			GptPWM0Start();
			Motor0_SetAngle(90);
//			Init_flag0 = 1;
//			enable_motor0 = 1;
		}
		if(Init_flag0 == 1)
		{
//			enable_motor0 = 1;
			Motor0_SetAngle(60);
//			Init_flag0 = 0;
//			Motor0_SetAngle((int)b_t2);
		}
		
//		printf("PULCNT:%d\r\n",Pulse_Cnt0);
//		printf("EXPCNT:%d\r\n",Pulse_exp_Cnt0);
//		printf("DSTSPD:%d\r\n",dstFrequency0);
		
//		GptPWM0Stop();
        vTaskDelay(10);
    }
}

void Motor0_SetAngle(int angle)
{
//	SetAngle0 = angle - CurAngle0;
//	CurAngle0 += SetAngle0;
	bool motor_initflag = 0;
//	if(SetAngle0<0)
//	{
//		SetAngle0 = -SetAngle0;
//		motor_dir0 = 1;
//	}
//	else motor_dir0 = 0;
	int delta = angle - CurAngle0;

    if(delta == 0)
    {
        return;
    }

    // 设置方向
    if(delta < 0)
    {
        motor_dir0 = 1;
        delta = -delta;
    }
    else
    {
        motor_dir0 = 0;
    }
	g_ioport.p_api->pinWrite(g_ioport.p_ctrl, BSP_IO_PORT_05_PIN_00, !motor_dir0);
	
	if(1 == enable_motor0)
	{
//		PWM0_Output(3200 * SetAngle0/360.0f);
		enable_motor0 = 0;
		// 测试重复定位精度
//		runFrequency0 = 1000;
		while(1)
		{
			if(motor_initflag == 0)
			{
				motor_initflag = 1;
				runFrequency0 = 1000;
				TIM0_Modify_Param(runFrequency0);
			}
//			PWM0_Output(3200 * SetAngle0/360.0f *17);
			PWM0_Output(3200 * (delta/360.0f) * 29);
			runCnt0++;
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
//			GptPWM0Stop();
//			moveDone0 = 1;
//			printf("PULCNT:%d\r\n",Pulse_Cnt0);
//			printf("EXPCNT:%d\r\n",Pulse_exp_Cnt0); 
//			printf("DSTSPD:%d\r\n",dstFrequency0);
//			getDstSpeed0();
			if(moveDone0)
			{
				moveDone0 = 0;
				M0 = 1;
				break;
			}
		}

//		PWM0_Output(3200 * delta/360.0f *17);
//		while(!moveDone0)
//		{
//			vTaskDelay(10);
//		}
//		moveDone0 = 0;
//		enable_motor0 = 1;
		CurAngle0 = angle;
	}
}
