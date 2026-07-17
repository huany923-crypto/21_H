#include "../ti_msp_dl_config.h"
#include "K230.h"
#include <string.h>
#include <stdlib.h>

/* 环形缓冲区 */
#define RX_BUF_SIZE 128
static volatile uint8_t  rx_buf[RX_BUF_SIZE];
static volatile uint16_t rx_head = 0;
static volatile uint16_t rx_tail = 0;

/* 行缓冲区 */
#define LINE_SIZE 32
static char line_buf[LINE_SIZE];
static uint8_t line_idx = 0;

/* 对外变量 */
volatile uint8_t  k230_cmd_ready = 0;
volatile uint8_t  k230_cmd_type  = CMD_NONE;
volatile uint8_t  k230_cmd_value = 0;
volatile uint32_t k230_rx_count  = 0;
char              k230_last_line[24] = "";

/* ===== 环形缓冲区操作 ===== */
static inline void ring_push(uint8_t byte)
{
    uint16_t next = (rx_head + 1) % RX_BUF_SIZE;
    if (next != rx_tail) {
        rx_buf[rx_head] = byte;
        rx_head = next;
    }
}

static inline int ring_pop(uint8_t *byte)
{
    if (rx_head == rx_tail) return 0;
    *byte = rx_buf[rx_tail];
    rx_tail = (rx_tail + 1) % RX_BUF_SIZE;
    return 1;
}

/* ===== 命令解析（单行） ===== */
static void parse_line(const char *line)
{
    if (strncmp(line, K230_STR_START, 5) == 0) {
        /* START 3 */
        k230_cmd_type  = CMD_START;
        k230_cmd_value = (uint8_t)(line[6] - '0');
        k230_cmd_ready = 1;
    }
    else if (strcmp(line, K230_STR_LEFT) == 0) {
        k230_cmd_type  = CMD_LEFT;
        k230_cmd_value = 0;
        k230_cmd_ready = 1;
    }
    else if (strcmp(line, K230_STR_RIGHT) == 0) {
        k230_cmd_type  = CMD_RIGHT;
        k230_cmd_value = 0;
        k230_cmd_ready = 1;
    }
    else if (strncmp(line, K230_STR_PATH, 4) == 0) {
        /* PATH 5 */
        k230_cmd_type  = CMD_PATH;
        k230_cmd_value = (uint8_t)(line[5] - '0');
        k230_cmd_ready = 1;
    }
    else {
        return; /* 未知命令，不更新 */
    }

    /* 保存最后一条完整命令原文 */
    strncpy(k230_last_line, line, sizeof(k230_last_line) - 1);
    k230_last_line[sizeof(k230_last_line) - 1] = '\0';
}

/* ===== UART1 中断 ===== */
void UART1_IRQHandler(void)
{
    uint32_t status = DL_UART_getEnabledInterruptStatus(K230_INST,
                        DL_UART_INTERRUPT_RX |
                        DL_UART_INTERRUPT_OVERRUN_ERROR);

    if (status & DL_UART_INTERRUPT_RX) {
        while (!DL_UART_isRXFIFOEmpty(K230_INST)) {
            uint8_t byte = DL_UART_receiveData(K230_INST);
            ring_push(byte);
            k230_rx_count++;
        }
        DL_UART_clearInterruptStatus(K230_INST, DL_UART_INTERRUPT_RX);
    }

    if (status & DL_UART_INTERRUPT_OVERRUN_ERROR) {
        (void)DL_UART_receiveData(K230_INST);
        DL_UART_clearInterruptStatus(K230_INST, DL_UART_INTERRUPT_OVERRUN_ERROR);
    }
}

/* ===== 对外函数 ===== */
void K230_Init(void)
{
    rx_head = 0;
    rx_tail = 0;
    line_idx = 0;
    k230_rx_count = 0;
    k230_cmd_ready = 0;
    k230_cmd_type = CMD_NONE;
    k230_cmd_value = 0;
    memset(k230_last_line, 0, sizeof(k230_last_line));

    NVIC_SetPriority(K230_INST_INT_IRQN, 1);
    NVIC_EnableIRQ(K230_INST_INT_IRQN);
}

void K230_Process(void)
{
    uint8_t byte;
    while (ring_pop(&byte)) {
        if (byte == '\n' || byte == '\r') {
            if (line_idx > 0) {
                line_buf[line_idx] = '\0';
                parse_line(line_buf);
                line_idx = 0;
            }
        }
        else if (line_idx < LINE_SIZE - 1) {
            line_buf[line_idx++] = (char)byte;
        }
    }
}

void K230_SendString(const char *str)
{
    while (*str) {
        DL_UART_transmitDataBlocking(K230_INST, *str++);
    }
}

void K230_ClearCmd(void)
{
    k230_cmd_ready = 0;
    k230_cmd_type = CMD_NONE;
    k230_cmd_value = 0;
}
