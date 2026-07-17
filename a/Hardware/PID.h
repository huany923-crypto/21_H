#ifndef __PID_H
#define __PID_H

extern float Kp,Ki,Kd;
extern float angle_Kp, angle_Ki, angle_Kd;
extern float angle_Actual;
extern float left_Out,right_Out,Out;
extern float angle_Error0, angle_Error1, angle_ErrorInt;
extern float right_Error0,right_Error1,right_Error2;
extern float left_Error0,left_Error1,left_Error2;

void PID_set_speed(int16_t left_Target,int16_t right_Target);
void PID_set_angle(float angle_Target);

#endif
