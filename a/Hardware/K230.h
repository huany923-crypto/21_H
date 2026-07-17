#ifndef __K230_H
#define __K230_H

#include <stdint.h>

/* K230 命令类型 */
#define CMD_NONE    0
#define CMD_START   1
#define CMD_LEFT    2
#define CMD_RIGHT   3
#define CMD_PATH    4

/* K230 命令字符串（供内部匹配） */
#define K230_STR_START  "START"
#define K230_STR_LEFT   "LEFT"
#define K230_STR_RIGHT  "RIGHT"
#define K230_STR_PATH   "PATH"

/* 对外变量 */
extern volatile uint8_t  k230_cmd_ready;
extern volatile uint8_t  k230_cmd_type;
extern volatile uint8_t  k230_cmd_value;
extern volatile uint32_t k230_rx_count;
extern char              k230_last_line[24];

/* 对外函数 */
void K230_Init(void);
void K230_Process(void);
void K230_SendString(const char *str);
void K230_ClearCmd(void);

#endif /* __K230_H */
