#include "key.h"
#include "Delay.h"
#include "OLED.h"

uint8_t KEY1,KEY2,KEY3,KEY4;

void Key_Init(void)
{
	NVIC_EnableIRQ(GPIO_MULTIPLE_GPIOB_INT_IRQN);
	NVIC_EnableIRQ(GPIOA_INT_IRQn);
}

void KEY_IRQHandler(void)
{
	if(DL_Interrupt_getStatusGroup(DL_INTERRUPT_GROUP_1,DL_INTERRUPT_GROUP1_GPIOB))
	{
		DL_Interrupt_clearGroup(DL_INTERRUPT_GROUP_1,DL_INTERRUPT_GROUP1_GPIOB);
		 if (DL_GPIO_getEnabledInterruptStatus(Key0_PORT, Key0_PIN_Key0_PIN)) {
            DL_GPIO_clearInterruptStatus(Key0_PORT, Key0_PIN_Key0_PIN);
            KEY1=1;  
        }
		 if (DL_GPIO_getEnabledInterruptStatus(Key1_PORT, Key1_PIN_Key1_PIN)) {
            DL_GPIO_clearInterruptStatus(Key1_PORT, Key1_PIN_Key1_PIN);
            KEY2=1;  
        }
		 if (DL_GPIO_getEnabledInterruptStatus(Key2_PORT, Key2_PIN_Key2_PIN)) {
            DL_GPIO_clearInterruptStatus(Key2_PORT, Key2_PIN_Key2_PIN);
            KEY3=1;  
        }
	}
	if(DL_Interrupt_getStatusGroup(DL_INTERRUPT_GROUP_1,DL_INTERRUPT_GROUP1_GPIOA))
	{
		DL_Interrupt_clearGroup(DL_INTERRUPT_GROUP_1,DL_INTERRUPT_GROUP1_GPIOA);
		 if (DL_GPIO_getEnabledInterruptStatus(Key3_PORT, Key3_PIN_Key3_PIN)) {
            DL_GPIO_clearInterruptStatus(Key3_PORT, Key3_PIN_Key3_PIN);
            KEY4=1;  
        }
	}  
}

uint8_t Get_Key()
{
   if(KEY1==1)
    {
			KEY1=0;
			return 1;  
    }
		if(KEY2==1)
    {
			KEY2=0;
			return 2;  
    }
		if(KEY3==1)
    {
			KEY3=0;
			return 3;  
    }
		if(KEY4==1)
    {
			KEY4=0;
			return 4;  
    }
   return 0;     
}
