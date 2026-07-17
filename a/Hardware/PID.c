#include "ti_msp_dl_config.h"
#include "Encoder.h"
#include "JY61P.h"
#include <stdlib.h> 
#include "math.h"
#include "gray.h"

float right_Actual,right_Out;
float Kp=2,Ki=0.05,Kd=0;
float right_Error0,right_Error1,right_Error2;

float left_Actual,left_Out;
float left_Error0,left_Error1,left_Error2;

extern int32_t right_speed,left_speed;

float angle_Target, angle_Actual, Out;
float angle_Kp=1, angle_Ki=0.0003, angle_Kd=0.1;
float angle_Error0, angle_Error1, angle_ErrorInt;

void PID_set_speed(int16_t left_Target,int16_t right_Target)
{
			right_Actual=abs(right_speed);
			
			right_Error2=right_Error1;
			right_Error1=right_Error0;
			right_Error0=abs(right_Target)-right_Actual;
			
			right_Out+=Kp*(right_Error0-right_Error1)+Ki*right_Error0+Kd*(right_Error0-2*right_Error1+right_Error2);
	

			if(right_Out>=30){right_Out=30;}
			if(right_Out<=0){right_Out=0;}
			
			if(right_Target>=0)
			{
				DL_GPIO_clearPins(Moter_right_PORT,Moter_right_right1_PIN);
				DL_GPIO_setPins(Moter_right_PORT,Moter_right_right2_PIN);
				DL_TimerG_setCaptureCompareValue(PWM_right_INST, right_Out, DL_TIMER_CC_1_INDEX);
			}
			if(right_Target<0)
			{
				DL_GPIO_setPins(Moter_right_PORT,Moter_right_right1_PIN);
				DL_GPIO_clearPins(Moter_right_PORT,Moter_right_right2_PIN);
				DL_TimerG_setCaptureCompareValue(PWM_right_INST, right_Out, DL_TIMER_CC_1_INDEX);
			}
			
			left_Actual=abs(left_speed);
			
			left_Error2=left_Error1;
			left_Error1=left_Error0;
			left_Error0=abs(left_Target)-left_Actual;
			
			left_Out+=Kp*(left_Error0-left_Error1)+Ki*left_Error0+Kd*(left_Error0-2*left_Error1+left_Error2);
			
			if(left_Out>=30){left_Out=30;}
			if(left_Out<=0){left_Out=0;}
			
			if(left_Target>0)
			{
				DL_GPIO_setPins(Moter_left1_PORT,Moter_left1_left1_PIN);
				DL_GPIO_clearPins(Moter_left2_PORT,Moter_left2_left_PIN);
				DL_TimerA_setCaptureCompareValue(PWM_left_INST,left_Out,DL_TIMER_CC_3_INDEX);
			}
			if(left_Target<0)
			{
				DL_GPIO_clearPins(Moter_left1_PORT,Moter_left1_left1_PIN);
				DL_GPIO_setPins(Moter_left2_PORT,Moter_left2_left_PIN);
				DL_TimerA_setCaptureCompareValue(PWM_left_INST,left_Out,DL_TIMER_CC_3_INDEX);
			}
	}

void PID_set_angle(float angle_Target)
{
			if (jy61p_data_updated)
					{
							jy61p_angle_t angle;
							JY61P_GetData(NULL, NULL, &angle, NULL);
							angle_Actual = angle.yaw;
					}
			angle_Error1 = angle_Error0;
			angle_Error0 = angle_Target - angle_Actual;
			
			if (fabs(angle_Error0) < 80)
			{
				angle_ErrorInt += angle_Error0;
			}
			else
			{
				angle_ErrorInt = 0;
			}
			if(angle_ErrorInt>30000)angle_ErrorInt=30000;
			if(angle_ErrorInt<-30000)angle_ErrorInt=-30000;
			Out = angle_Kp * angle_Error0 + angle_Ki * angle_ErrorInt + angle_Kd * (angle_Error0 - angle_Error1);
			
			if (Out > 50) {Out = 50;}
			if (Out < -50) {Out = -50;}
			if(angle_Error0<0)//ÓÒ×ª
			{
				DL_GPIO_setPins(Moter_right_PORT,Moter_right_right1_PIN);
				DL_GPIO_clearPins(Moter_right_PORT,Moter_right_right2_PIN);
				DL_TimerG_setCaptureCompareValue(PWM_right_INST, fabs(Out), DL_TIMER_CC_1_INDEX);
				DL_GPIO_setPins(Moter_left1_PORT,Moter_left1_left1_PIN);
				DL_GPIO_clearPins(Moter_left2_PORT,Moter_left2_left_PIN);
				DL_TimerA_setCaptureCompareValue(PWM_left_INST,fabs(Out),DL_TIMER_CC_3_INDEX);
			}
			if(angle_Error0>0)//×ó×ª
			{
				DL_GPIO_clearPins(Moter_right_PORT,Moter_right_right1_PIN);
				DL_GPIO_setPins(Moter_right_PORT,Moter_right_right2_PIN);
				DL_TimerG_setCaptureCompareValue(PWM_right_INST, fabs(Out), DL_TIMER_CC_1_INDEX);
				DL_GPIO_clearPins(Moter_left1_PORT,Moter_left1_left1_PIN);
				DL_GPIO_setPins(Moter_left2_PORT,Moter_left2_left_PIN);
				DL_TimerA_setCaptureCompareValue(PWM_left_INST,fabs(Out),DL_TIMER_CC_3_INDEX);
			}
}

//int Tracking_PID_Calc(PID_TypeDef *pid, float err)
//{
//    /* 1. ???? */
//    pid->err = err;
//    /* 2. ?????(???????) */
//    pid->err_diff = pid->err - pid->last_err;
//    pid->last_err = pid->err;
//     
//    pid->err_sum = PID_Limit(pid->err_sum, -PID_INTEGRAL_LIMIT, PID_INTEGRAL_LIMIT);
//    /* 4. ??? PID ?? */
//    pid->output = pid->kp * pid->err+pid->kd * pid->err_diff;
//    /* 5. ???? */
//    pid->output = PID_Limit(pid->output, -PID_OUTPUT_LIMIT, PID_OUTPUT_LIMIT);
//    return (int)(pid->output);
//}
