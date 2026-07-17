#ifndef __KEY_H
#define __KEY_H

#include "ti_msp_dl_config.h"

void Key_Init(void);
uint8_t Get_Key();
void KEY_IRQHandler(void);

#endif
