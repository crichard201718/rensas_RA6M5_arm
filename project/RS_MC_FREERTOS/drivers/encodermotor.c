#include "encodermotor.h"
#include "FreeRTOSConfig.h"
volatile int32_t encoder_a_count = 0;//??????A???????
//1?????2?????0?????
volatile int8_t encoder_a_direction = 0;//??????A?????
volatile int32_t encoder_b_count = 0;
volatile int8_t encoder_b_direction = 0;
volatile int32_t target_pulse=1080; 
volatile float Kp=0.08f;
static timer_info_t gTimerInfo;
//static char m[20]={0};

//void uart7_wait_for_tx(void);

motor_t motor_a = {
	.pwm_timer = 5,
	.encoder_timer = 7,
	.ain1_pin = BSP_IO_PORT_03_PIN_11,//A???????????1
	.ain2_pin = BSP_IO_PORT_03_PIN_12//A???????????2
};//?????

motor_t motor_b = {
	.pwm_timer = 6,
	.encoder_timer = 8,
	.ain1_pin = BSP_IO_PORT_09_PIN_07,//B???????????1
	.ain2_pin = BSP_IO_PORT_09_PIN_00,//B???????????2
};//?????

//???????????
void MOTOR_Init(void)
{
	 fsp_err_t err = g_timer5.p_api->open(g_timer5.p_ctrl, g_timer5.p_cfg);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	 err = g_timer6.p_api->open(g_timer6.p_ctrl, g_timer6.p_cfg);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);

	 err = g_timer7.p_api->open(g_timer7.p_ctrl, g_timer7.p_cfg);
    if(FSP_SUCCESS != err)
        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	 err = g_timer8.p_api->open(g_timer8.p_ctrl, g_timer8.p_cfg);
    if(FSP_SUCCESS != err)
       printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	 err = g_timer9.p_api->open(g_timer9.p_ctrl, g_timer9.p_cfg);
    if(FSP_SUCCESS != err)
       printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
//    err = g_timer5.p_api->infoGet(g_timer5.p_ctrl, &gTimerInfo);
//    if(FSP_SUCCESS != err)
//        printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
//    gPeriod = gTimerInfo.period_counts;
//    gStep = gPeriod/1500;
	
	err = g_timer7.p_api->enable(g_timer7.p_ctrl);
	if(FSP_SUCCESS != err)
       printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	err = g_timer8.p_api->enable(g_timer8.p_ctrl);
	if(FSP_SUCCESS != err)
       printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	err = g_timer5.p_api->start(g_timer5.p_ctrl);
    if(FSP_SUCCESS != err)
       printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	err = g_timer6.p_api->start(g_timer6.p_ctrl);
    if(FSP_SUCCESS != err)
       printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	err = g_timer7.p_api->start(g_timer7.p_ctrl);
    if(FSP_SUCCESS != err)
       printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	err = g_timer8.p_api->start(g_timer8.p_ctrl);
    if(FSP_SUCCESS != err)
       printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
	
	err = g_timer9.p_api->start(g_timer9.p_ctrl);
    if(FSP_SUCCESS != err)
       printf("Function:%s\tLine:%d\r\n", __FUNCTION__, __LINE__);
}

// ??????????
void motor_set_direction(motor_t *motor, uint8_t direction)
{
    switch(direction) {
        case 0:  // ??
            g_ioport.p_api->pinWrite(&g_ioport_ctrl, motor->ain1_pin, BSP_IO_LEVEL_LOW);
            g_ioport.p_api->pinWrite(&g_ioport_ctrl, motor->ain2_pin, BSP_IO_LEVEL_LOW);
            break;
        case 1:  // ???
            g_ioport.p_api->pinWrite(&g_ioport_ctrl, motor->ain1_pin, BSP_IO_LEVEL_HIGH);
            g_ioport.p_api->pinWrite(&g_ioport_ctrl, motor->ain2_pin, BSP_IO_LEVEL_LOW);
            break;
        case 2:  // ???
            g_ioport.p_api->pinWrite(&g_ioport_ctrl, motor->ain1_pin, BSP_IO_LEVEL_LOW);
            g_ioport.p_api->pinWrite(&g_ioport_ctrl, motor->ain2_pin, BSP_IO_LEVEL_HIGH);
            break;
        case 3:  // ???
            g_ioport.p_api->pinWrite(&g_ioport_ctrl, motor->ain1_pin, BSP_IO_LEVEL_HIGH);
            g_ioport.p_api->pinWrite(&g_ioport_ctrl, motor->ain2_pin, BSP_IO_LEVEL_HIGH);
            break;
    }
}

// ????PWM?????0-100%??
void motor_set_pwm(motor_t *motor, uint8_t duty)
{
    uint32_t period = 0;
    uint32_t duty_cycle = 0;
    
	duty = 100 - duty;
    // ???????????
    switch(motor->pwm_timer) {
        case 5:
            //R_GPT_PeriodGet(&g_timer5_ctrl, &period);
			g_timer5.p_api->infoGet(g_timer5.p_ctrl,&gTimerInfo);
			period=gTimerInfo.period_counts;
            duty_cycle = (period * duty) / 100;
            R_GPT_DutyCycleSet(&g_timer5_ctrl, duty_cycle, GPT_IO_PIN_GTIOCA);
            break;
        case 6:
            //R_GPT_PeriodGet(&g_timer6_ctrl, &period);
			g_timer6.p_api->infoGet(g_timer6.p_ctrl,&gTimerInfo);
			period=gTimerInfo.period_counts;
            duty_cycle = (period * duty) / 100;
            R_GPT_DutyCycleSet(&g_timer6_ctrl, duty_cycle, GPT_IO_PIN_GTIOCA);
            break;
    }
}

void g_timer7_callback(timer_callback_args_t * p_args)
{
	bsp_io_level_t b_phase_level;
    R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_03_PIN_03, &b_phase_level);
	//printf("%d\r\n",p_args->event);
	if(TIMER_EVENT_CAPTURE_A==p_args->event)
	{
		 if (BSP_IO_LEVEL_HIGH == b_phase_level) {
            // B???????????? (????????????????????????¦Ë??????????????????)
            encoder_a_direction = 1;
            encoder_a_count++;
        } else {
            // B????????????
            encoder_a_direction = 2;
            encoder_a_count--;
		}
	}
}

void g_timer8_callback(timer_callback_args_t* p_args)
{
	bsp_io_level_t b_phase_level;
    R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_01_PIN_06, &b_phase_level);
	if(TIMER_EVENT_CAPTURE_A==p_args->event)
	{
		 if (BSP_IO_LEVEL_HIGH == b_phase_level) {
            // B???????????? (????????????????????????¦Ë??????????????????)
            encoder_b_direction = 1;
            encoder_b_count++;
        } else {
            // B????????????
            encoder_b_direction = 2;
            encoder_b_count--;
		}
	}
}

void g_timer9_callback(timer_callback_args_t * p_args)
{
	if(p_args->event==TIMER_EVENT_CYCLE_END)
	{
		int32_t error_a = target_pulse - encoder_a_count;
		int32_t error_b = target_pulse - encoder_b_count;
		
		if (error_a <= 0) {
			motor_set_pwm(&motor_a, 0);
			motor_set_direction(&motor_a, 0);
		} else {
			uint8_t duty = (uint8_t)(Kp * error_a);   // ????????????????
			if (duty > 30) duty = 30;
			if (duty < 0) duty = 0;
			motor_set_pwm(&motor_a, duty);
			motor_set_direction(&motor_a, 1);
			//printf("%d\r\n",duty);
//			sprintf(m, "error_a:%d\r\n",error_a);
//        g_uart7.p_api->write(g_uart7.p_ctrl, (uint8_t*)m, strlen(m));
			
		}
		if (error_b <= 0) {
			motor_set_pwm(&motor_b, 0);
			motor_set_direction(&motor_b, 0);
		} else {
			uint8_t duty = (uint8_t)(Kp * error_b);   // ????????????????
			if (duty > 30) duty = 30;
			if (duty < 0) duty = 0;
			motor_set_pwm(&motor_b, duty);
			motor_set_direction(&motor_b, 1);
//			sprintf(m, "error_b:%d\r\n",error_b);
//        g_uart7.p_api->write(g_uart7.p_ctrl, (uint8_t*)m, strlen(m));
		}
	}
}

//static volatile int g_uart7_tx_complete = 0;

//void uart7_callback(uart_callback_args_t * p_args)
//{
//    if (p_args->event == UART_EVENT_TX_COMPLETE)
//    {
//        g_uart7_tx_complete = 1;
//    }
//    
//}

//static void uart7_wait_for_tx(void)
//{
//    while (!g_uart7_tx_complete);
//    g_uart7_tx_complete = 0;
//}


/* ??§Õ???????,?????printf */
//int fputc(int ch, FILE * f)
//{
//	(void)f;

//	/* ??????????? */
//	g_uart7.p_api->write(g_uart7.p_ctrl, (uint8_t const * const)&ch, 1);
//	
//	/* ?????????? */
//	uart7_wait_for_tx();
//    
//	return ch;
//}