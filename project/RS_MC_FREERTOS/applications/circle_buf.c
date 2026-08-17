#include "app.h"
#include <string.h>
#include <stdio.h>
//char line[32];
//int line_len=0;
//uint8_t ch;
#define STATE_WAIT_AA    0   // 等待第一个帧头 0xAA
#define STATE_WAIT_55    1   // 等待第二个帧头 0x55
#define STATE_RECV_DATA  2   // 接收 12 字节数据
#define STATE_RECV_CHK   3   // 接收校验和


static uint8_t pkt_buf[16];
static int pkt_idx = 0;
static int state = STATE_WAIT_AA;
static uint8_t calc_checksum;  // 计算出的累加和（仅帧头+数据）
//static volatile int g_uart2_tx_complete = 0;
float x,y,z= 0.0;//x,y,z变量，在h文件中进行了外部定义extern
uint8_t zhua_flag=0;

uint8_t ik_flag = 0;

fsp_err_t  uart7_txdata(char* s)
{
	fsp_err_t err=g_uart7.p_api->write(g_uart7.p_ctrl,(uint8_t*)s,strlen(s));
	return err;
}

static int32_t circlebuf_put(struct circle_buf *pcb, uint8_t v)
{
    uint32_t next_w;

    /* 计算"下一个写位置", 如果越界就要设置为0 */
    next_w = pcb->w + 1;
    if (next_w == pcb->max_len)
        next_w = 0;
    
    /* 未满? */
    if (next_w != pcb->r)
    {
        /* 写入数据 */
        pcb->buffer[pcb->w] = v;

        /* 设置下一个写位置 */
        pcb->w = next_w;
        return 0;
    }
    return -1;
}

static int32_t circlebuf_get(struct circle_buf *pcb, uint8_t *pv)
{
    /* 不空? */
    if (pcb->w != pcb->r)
    {
        /* 读出数据 */
        *pv = pcb->buffer[pcb->r];
        
        /* 计算"下一个读位置", 如果越界就要设置为0 */
        pcb->r++;
        if (pcb->r == pcb->max_len)
            pcb->r = 0;
        
        return 0;
    }
    return -1;
}

//void data_get(void)
//{
//	 if (g_rx_buf.get(&g_rx_buf, &ch) == 0)
//        {
//            /* 将字符存入行缓冲区（防溢出） */
//            if (line_len < (int)sizeof(line) - 1) {
//                line[line_len++] = (char)ch;
//            }

//            /* 2. 如果遇到换行符，表示一行结束，进行解析 */
//            if (ch == '\n')
//            {
//                /* 去除行尾的 \r 和 \n（可能同时存在 \r\n） */
//                if (line_len >= 2 && line[line_len-2] == '\r') {
//                    line[line_len-2] = '\0';   // 同时去掉 \r 和 \n
//                    line_len -= 2;
//                } else {
//                    line[line_len-1] = '\0';   // 只去掉 \n
//                    line_len--;
//                }

//                /* 3. 解析三个浮点数 */
//                float x, y, z;
//                if (sscanf(line, "x:%f,y:%f,z:%f", &x, &y, &z) == 3) {
//                    printf("Parsed: x=%.3f, y=%.3f, z=%.3f\r\n", x, y, z);
//                    // 在这里使用 x, y, z 做其他处理
//                } else {
//                    printf("Invalid line: %s\r\n", line);
//                }

//                /* 4. 清空行缓冲区，准备下一行 */
//                line_len = 0;
//            }
//        }
//	
//}

//void data_get2(float* a,float* b,float* c)
//{
//	uint8_t ch;
////	uart7_txdata("1");
//	if(g_rx_buf.get(&g_rx_buf,&ch)!= 0)
//	{
////		uart7_txdata("1");
//		return;
//	}
//	switch(state)
//	{
//		case STATE_WAIT_AA:
//			if(ch==0xAA)
//			{
////				uart7_txdata("1");
//				pkt_buf[0]=ch;
//				calc_checksum=ch;
//				pkt_idx=1;
//				state=STATE_WAIT_55;
//			}
////			uart7_txdata("1");
//			break;
//		case STATE_WAIT_55:
//			if(ch==0x55)
//			{
//				pkt_buf[1]=ch;
//				calc_checksum+=ch;
//				pkt_idx=2;
//				state=STATE_RECV_DATA;
//			}
//			else
//			{
//				if(ch==0xAA)
//				{
//					pkt_buf[0]=ch;
//					calc_checksum=ch;
//					pkt_idx=1;
//					state=STATE_WAIT_55;
//				}
//				else // 非0x55/0xAA，完全重置状态机
//				{
//					state=STATE_WAIT_AA;
//					pkt_idx=0;
//					calc_checksum=0;
//				}
//			}
////			uart7_txdata("2");
//			break;
//		case STATE_RECV_DATA:
//			pkt_buf[pkt_idx]=ch;
//			calc_checksum+=ch;
//			pkt_idx++;
//			if(pkt_idx==14)
//			{
//				state=STATE_RECV_CHK;
//			}
//			break;
//		case STATE_RECV_CHK:
//			pkt_buf[pkt_idx] = ch;   // 第15字节
//            // 验证校验和
//            if (ch == calc_checksum) {
//                // 校验通过，解析数据（帧头后的12字节）
//                float x1 = 0, y2 = 0, z3 = 0;
//                // 使用联合体转换（假设小端序）
//                union {
//                    uint8_t b[12];
//                    float f[3];
//                } u;
//                memcpy(u.b, &pkt_buf[2], 12);  // 从第2字节开始是数据
//                x1 = u.f[0];
//                y2 = u.f[1];
//                z3 = u.f[2];
//				
//				static char message[100]={0};
////				// 1. 先打印变量的原始值（十六进制+十进制）
////sprintf(message, "x1: 0x%08X, val=%.3f\r\n", *(uint32_t*)&x1, x1);
////uart7_txdata(message);

////// 2. 再打印最终的数据包
////sprintf(message,"Packet OK: x=%.3f, y=%.3f, z=%.3f\r\n",x1,y2,z3);
////uart7_txdata(message);
////				sprintf(message,"Packet OK: x=%.3f, y=%.3f, z=%.3f\r\n",x1,y2,z3);
////                uart7_txdata(message);
//				*a=x1;
//				*b=y2;
//				*c=z3;
//                // 这里可以将 x,y,z 赋值给全局变量或触发其他处理
//				x = *a;
//				y = *b;
//				z = *c;
//				ik_flag = 1;
//            } else {
//				static char message[100]={0};
//				sprintf(message,"Checksum error: recv=0x%02X, calc=0x%02X\r\n",ch, calc_checksum);
//                uart7_txdata(message);
//            }
//            // 无论成功与否，重置状态机，准备下一个包
//            state = STATE_WAIT_AA;
//            pkt_idx = 0;
//            break;
//		default:
//			state=STATE_WAIT_AA;
//			pkt_idx=0;
//			break;
//	}
//}

void data_get2(float* a,float* b,float* c)
{
	uint8_t ch;
//	uart7_txdata("1");
	if(g_rx_buf.get(&g_rx_buf,&ch)!= 0)
	{
//		uart7_txdata("1");
		return;
	}
	switch(state)
	{
		case STATE_WAIT_AA:
			if(ch==0xAA)
			{
//				uart7_txdata("1");
				pkt_buf[0]=ch;
				calc_checksum=ch;
				pkt_idx=1;
				state=STATE_WAIT_55;
			}
//			uart7_txdata("1");
			break;
		case STATE_WAIT_55:
			if(ch==0x55)
			{
				pkt_buf[1]=ch;
				calc_checksum+=ch;
				pkt_idx=2;
				state=STATE_RECV_DATA;
			}
			else
			{
				if(ch==0xAA)
				{
					pkt_buf[0]=ch;
					calc_checksum=ch;
					pkt_idx=1;
					state=STATE_WAIT_55;
				}
				else // 非0x55/0xAA，完全重置状态机
				{
					state=STATE_WAIT_AA;
					pkt_idx=0;
					calc_checksum=0;
				}
			}
//			uart7_txdata("2");
			break;
		case STATE_RECV_DATA:
			pkt_buf[pkt_idx]=ch;
			calc_checksum+=ch;
			pkt_idx++;
			if(pkt_idx==15)
			{
				state=STATE_RECV_CHK;
			}
			break;
		case STATE_RECV_CHK:
			pkt_buf[pkt_idx] = ch;   // 第15字节
            // 验证校验和
            if (ch == calc_checksum) {
                // 校验通过，解析数据（帧头后的12字节）
                float x1 = 0, y2 = 0, z3 = 0;
                // 使用联合体转换（假设小端序）
                union {
                    uint8_t b[12];
                    float f[3];
                } u;
                memcpy(u.b, &pkt_buf[2], 12);  // 从第2字节开始是数据
                x1 = u.f[0];
                y2 = u.f[1];
                z3 = u.f[2];
				
//				static char message[100]={0};w
//				// 1. 先打印变量的原始值（十六进制+十进制）
//sprintf(message, "x1: 0x%08X, val=%.3f\r\n", *(uint32_t*)&x1, x1);
//uart7_txdata(message);

//// 2. 再打印最终的数据包
//sprintf(message,"Packet OK: x=%.3f, y=%.3f, z=%.3f\r\n",x1,y2,z3);
//uart7_txdata(message);
//				sprintf(message,"Packet OK: x=%.3f, y=%.3f, z=%.3f\r\n",x1,y2,z3);
//                uart7_txdata(message);
				*a=x1;
				*b=y2;
				*c=z3;
                // 这里可以将 x,y,z 赋值给全局变量或触发其他处理
				x = *a;
				y = *b;
				z = *c;
				if(pkt_buf[14]==0x00)
				{
					zhua_flag=1;
				}
				else if(pkt_buf[14]==0x01)
				{
					zhua_flag=2;
				}
				ik_flag = 1;
            } else {
				static char message[100]={0};
				sprintf(message,"Checksum error: recv=0x%02X, calc=0x%02X\r\n",ch, calc_checksum);
                uart7_txdata(message);
            }
            // 无论成功与否，重置状态机，准备下一个包
            state = STATE_WAIT_AA;
            pkt_idx = 0;
            break;
		default:
			state=STATE_WAIT_AA;
			pkt_idx=0;
			break;
	}
}

static uint8_t rx_buf[256];
circle_buf_t g_rx_buf;

void circlebuf_init(void)
{
    g_rx_buf.r = g_rx_buf.w = 0;
    g_rx_buf.buffer  = rx_buf;
    g_rx_buf.max_len = sizeof(rx_buf);
    g_rx_buf.get = circlebuf_get;
    g_rx_buf.put = circlebuf_put;
	fsp_err_t err = g_uart2.p_api->open(g_uart2.p_ctrl, g_uart2.p_cfg);
    if (err != FSP_SUCCESS) {
        uart7_txdata("UART2 open fail\r\n"); // 错误处理
    }
	else if(err ==FSP_SUCCESS)
	{
		uart7_txdata("UART2 open success\r\n");
	}
}


void uart2_callback(uart_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case UART_EVENT_TX_COMPLETE:
        {
//            g_uart2_tx_complete  = 1;
            break;
        }
        case UART_EVENT_RX_CHAR:
        {
			uart7_txdata((char *)rx_buf);
            g_rx_buf.put(&g_rx_buf, (uint8_t)p_args->data);
            break;
        }
        default:
        {
            break;
        }
    }
}

//void uart2_wait_for_tx(void)
//{
//    while (!g_uart2_tx_complete);
//    g_uart2_tx_complete = 0;
//}






