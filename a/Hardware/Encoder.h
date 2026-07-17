#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>

extern volatile int32_t g_rightencoderCount;
extern volatile int32_t g_leftencoderCount;

extern volatile int32_t g_rightspeed;
extern volatile int32_t g_leftspeed;

void Encoder_Init(void);
int32_t Get_right_speed(void);
int32_t Get_left_speed(void);
void Encoder_right_IRQHandler(void);
void Encoder_left_IRQHandler(void);

#endif
