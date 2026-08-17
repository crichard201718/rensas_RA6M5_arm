/*
 * app.h
 *
 *  Created on: 2023年3月31日
 *      Author: slhuan
 */
#ifndef __APP_H__
#define __APP_H__
#include "hal_data.h"
//#include "hal_data.c"
extern float a_t0;
extern float a_t1;
extern float a_t2;
extern float a_t3;

extern float b_t0;
extern float b_t1;
extern float b_t2;
extern float b_t3;

extern float x;
extern float y;
extern float z;

typedef struct circle_buf {
    uint32_t r;
    uint32_t w;
    uint32_t max_len;
    uint8_t  *buffer;
    int32_t (*put)(struct circle_buf *pcb, uint8_t v);
    int32_t (*get)(struct circle_buf *pcb, uint8_t *pv);
}circle_buf_t;

void BreathingLights(void);
int Arm_IK_Pose(float x, float y, float z, float phi,
                float *t0, float *t1, float *t2, float *t3);
void Datadistribution(void);

void circlebuf_init(void);
void data_get(void);
void data_get2(float* a,float* b,float* c);
void uart2_wait_for_tx(void);
void uart2_callback(uart_callback_args_t * p_args);
extern circle_buf_t g_rx_buf;
fsp_err_t  uart7_txdata(char* s);

#endif
