/*
 * Copyright (c) 2021, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
#include "ti_msp_dl_config.h"
#include "OLED.h"
#include "delay.h"
#include "Key.h"
#include "tb6612.h"
#include "Encoder.h"
#include "PID.h"
#include "gray.h"
#include "JY61P.h"
#include "K230.h"

int32_t right_speed = 0,left_speed = 0; 
uint16_t i=0,j=0;
uint8_t turn_state = 0;      // 0=????,1=????
float target_angle = 0; 
int16_t delay_count=0;

int main(void)
{
    SYSCFG_DL_init();
		OLED_Init();
		Key_Init();
		tb6612_Init();
		Encoder_Init();
		JY61P_Init();
		K230_Init();

		NVIC_EnableIRQ(TIMER_1ms_INST_INT_IRQN);
		JY61P_CalibrateZero();
		OLED_ShowString(3,1,"Kp:");
		OLED_ShowString(4,5,"RX:");
		OLED_ShowString(4,11,"C:");
    
    while (1)
		{
			K230_Process();

			OLED_ShowSignedNum(1,1,left_speed,5);
			OLED_ShowSignedNum(2,1,right_speed,5);
			OLED_ShowFNum(2,10,angle_Actual,5,2);
			OLED_ShowNum(3,1,crossroads,3);
			OLED_ShowNum(4,1,Count,3);
			OLED_ShowNum(4,5,k230_rx_count,4);

			OLED_ShowString(4,11,"  ");
			if (k230_cmd_type == CMD_START)
			{
				OLED_ShowString(4,11,"ST");
				OLED_ShowNum(4,13,k230_cmd_value,1);
			}
			else if (k230_cmd_type == CMD_PATH)
			{
				OLED_ShowString(4,11,"PA");
				OLED_ShowNum(4,13,k230_cmd_value,1);
			}
			else if (k230_cmd_type == CMD_LEFT)
			{
				OLED_ShowString(4,11,"LE");
			}
			else if (k230_cmd_type == CMD_RIGHT)
			{
				OLED_ShowString(4,11,"RI");
			}

			uint8_t key=Get_Key();
      if(key==1)
        {
					angle_Kp+=0.05;
        }
			if(key==2)
       {
         angle_Ki+=0.05;
       }
			 if(key==3)
       {
         angle_Kd+=0.05;
       }
			 if(key==4)
       {
				 K230_ClearCmd();
       }
		}
}
void TIMER_1ms_INST_IRQHandler(void)
{
	i++;
	if(i>20)
	{
    left_speed = Get_left_speed();
		right_speed = Get_right_speed();
		i=0;
	}
	 switch(turn_state)
    {
        case 0:
            gray();
            if(crossroads == 1)
            {
               turn_state = 1;
               delay_count = 0;
							 crossroads=0;
            }
            break;

        case 1: 
            delay_count++;
						PID_set_speed(40,40);
            if(delay_count >= 300)
            {
								Stop();
                turn_state = 2;
                delay_count = 0;
            }
            break;

        case 2:
            PID_set_angle(90);
            delay_count++;
            if(delay_count >= 400)
            {
								Stop();
                turn_state = 0;
                delay_count = 0;
            }
            break;
    }
}

void GROUP1_IRQHandler(void)
{
	KEY_IRQHandler();
	Encoder_right_IRQHandler();
	Encoder_left_IRQHandler();
}



