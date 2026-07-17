#include "ti_msp_dl_config.h"

void tb6612_Init(void)
{
	DL_TimerG_startCounter(PWM_right_INST);
	DL_TimerA_startCounter(PWM_left_INST);
}

void Stop(void)
{
	DL_GPIO_setPins(Moter_right_PORT,Moter_right_right1_PIN);
	DL_GPIO_setPins(Moter_right_PORT,Moter_right_right2_PIN);
	DL_TimerG_setCaptureCompareValue(PWM_right_INST, 0, DL_TIMER_CC_1_INDEX);
	DL_GPIO_setPins(Moter_left1_PORT,Moter_left1_left1_PIN);
	DL_GPIO_setPins(Moter_left2_PORT,Moter_left2_left_PIN);
	DL_TimerA_setCaptureCompareValue(PWM_left_INST,0,DL_TIMER_CC_3_INDEX);
}

void Go_Ahead(void)
{
	DL_GPIO_clearPins(Moter_right_PORT,Moter_right_right1_PIN);
	DL_GPIO_setPins(Moter_right_PORT,Moter_right_right2_PIN);
	DL_TimerG_setCaptureCompareValue(PWM_right_INST, 50, DL_TIMER_CC_1_INDEX);
	DL_GPIO_setPins(Moter_left1_PORT,Moter_left1_left1_PIN);
	DL_GPIO_clearPins(Moter_left2_PORT,Moter_left2_left_PIN);
	DL_TimerA_setCaptureCompareValue(PWM_left_INST,50,DL_TIMER_CC_3_INDEX);
}

void Turn_left(void)
{
	DL_GPIO_clearPins(Moter_right_PORT,Moter_right_right1_PIN);
	DL_GPIO_setPins(Moter_right_PORT,Moter_right_right2_PIN);
	DL_TimerG_setCaptureCompareValue(PWM_right_INST, 50, DL_TIMER_CC_1_INDEX);
	DL_GPIO_clearPins(Moter_left1_PORT,Moter_left1_left1_PIN);
	DL_GPIO_setPins(Moter_left2_PORT,Moter_left2_left_PIN);
	DL_TimerA_setCaptureCompareValue(PWM_left_INST,50,DL_TIMER_CC_3_INDEX);
}

void Turn_right(void)
{
	DL_GPIO_setPins(Moter_right_PORT,Moter_right_right1_PIN);
	DL_GPIO_clearPins(Moter_right_PORT,Moter_right_right2_PIN);
	DL_TimerG_setCaptureCompareValue(PWM_right_INST, 50, DL_TIMER_CC_1_INDEX);
	DL_GPIO_setPins(Moter_left1_PORT,Moter_left1_left1_PIN);
	DL_GPIO_clearPins(Moter_left2_PORT,Moter_left2_left_PIN);
	DL_TimerA_setCaptureCompareValue(PWM_left_INST,50,DL_TIMER_CC_3_INDEX);
}
