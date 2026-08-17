/* generated vector source file - do not edit */
        #include "bsp_api.h"
        /* Do not build these data structures if no interrupts are currently allocated because IAR will have build errors. */
        #if VECTOR_DATA_IRQ_COUNT > 0
        BSP_DONT_REMOVE const fsp_vector_t g_vector_table[BSP_ICU_VECTOR_MAX_ENTRIES] BSP_PLACE_IN_SECTION(BSP_SECTION_APPLICATION_VECTORS) =
        {
                        [0] = sci_uart_rxi_isr, /* SCI7 RXI (Received data full) */
            [1] = sci_uart_txi_isr, /* SCI7 TXI (Transmit data empty) */
            [2] = sci_uart_tei_isr, /* SCI7 TEI (Transmit end) */
            [3] = sci_uart_eri_isr, /* SCI7 ERI (Receive error) */
            [4] = gpt_counter_overflow_isr, /* GPT0 COUNTER OVERFLOW (Overflow) */
            [5] = gpt_counter_overflow_isr, /* GPT1 COUNTER OVERFLOW (Overflow) */
            [6] = gpt_counter_overflow_isr, /* GPT2 COUNTER OVERFLOW (Overflow) */
            [7] = gpt_counter_overflow_isr, /* GPT3 COUNTER OVERFLOW (Overflow) */
            [8] = gpt_counter_overflow_isr, /* GPT4 COUNTER OVERFLOW (Overflow) */
            [9] = sci_uart_rxi_isr, /* SCI2 RXI (Received data full) */
            [10] = sci_uart_txi_isr, /* SCI2 TXI (Transmit data empty) */
            [11] = sci_uart_tei_isr, /* SCI2 TEI (Transmit end) */
            [12] = sci_uart_eri_isr, /* SCI2 ERI (Receive error) */
            [13] = gpt_capture_a_isr, /* GPT7 CAPTURE COMPARE A (Compare match A) */
            [14] = gpt_capture_a_isr, /* GPT8 CAPTURE COMPARE A (Compare match A) */
            [15] = gpt_counter_overflow_isr, /* GPT9 COUNTER OVERFLOW (Overflow) */
        };
        const bsp_interrupt_event_t g_interrupt_event_link_select[BSP_ICU_VECTOR_MAX_ENTRIES] =
        {
            [0] = BSP_PRV_IELS_ENUM(EVENT_SCI7_RXI), /* SCI7 RXI (Received data full) */
            [1] = BSP_PRV_IELS_ENUM(EVENT_SCI7_TXI), /* SCI7 TXI (Transmit data empty) */
            [2] = BSP_PRV_IELS_ENUM(EVENT_SCI7_TEI), /* SCI7 TEI (Transmit end) */
            [3] = BSP_PRV_IELS_ENUM(EVENT_SCI7_ERI), /* SCI7 ERI (Receive error) */
            [4] = BSP_PRV_IELS_ENUM(EVENT_GPT0_COUNTER_OVERFLOW), /* GPT0 COUNTER OVERFLOW (Overflow) */
            [5] = BSP_PRV_IELS_ENUM(EVENT_GPT1_COUNTER_OVERFLOW), /* GPT1 COUNTER OVERFLOW (Overflow) */
            [6] = BSP_PRV_IELS_ENUM(EVENT_GPT2_COUNTER_OVERFLOW), /* GPT2 COUNTER OVERFLOW (Overflow) */
            [7] = BSP_PRV_IELS_ENUM(EVENT_GPT3_COUNTER_OVERFLOW), /* GPT3 COUNTER OVERFLOW (Overflow) */
            [8] = BSP_PRV_IELS_ENUM(EVENT_GPT4_COUNTER_OVERFLOW), /* GPT4 COUNTER OVERFLOW (Overflow) */
            [9] = BSP_PRV_IELS_ENUM(EVENT_SCI2_RXI), /* SCI2 RXI (Received data full) */
            [10] = BSP_PRV_IELS_ENUM(EVENT_SCI2_TXI), /* SCI2 TXI (Transmit data empty) */
            [11] = BSP_PRV_IELS_ENUM(EVENT_SCI2_TEI), /* SCI2 TEI (Transmit end) */
            [12] = BSP_PRV_IELS_ENUM(EVENT_SCI2_ERI), /* SCI2 ERI (Receive error) */
            [13] = BSP_PRV_IELS_ENUM(EVENT_GPT7_CAPTURE_COMPARE_A), /* GPT7 CAPTURE COMPARE A (Compare match A) */
            [14] = BSP_PRV_IELS_ENUM(EVENT_GPT8_CAPTURE_COMPARE_A), /* GPT8 CAPTURE COMPARE A (Compare match A) */
            [15] = BSP_PRV_IELS_ENUM(EVENT_GPT9_COUNTER_OVERFLOW), /* GPT9 COUNTER OVERFLOW (Overflow) */
        };
        #endif