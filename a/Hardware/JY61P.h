#ifndef JY61P_H
#define JY61P_H

#include <stdint.h>
#include <stdbool.h>

#define JY61P_PACKET_ACCEL     0x51
#define JY61P_PACKET_GYRO      0x54
#define JY61P_PACKET_ANGLE     0x53
#define JY61P_PACKET_MAG       0x56

typedef struct {
    float x;
    float y; 
    float z;
} jy61p_accel_t;

typedef struct {
    float x;  
    float y;  
    float z;   
} jy61p_gyro_t;

typedef struct {
    float roll;  
    float pitch;  
    float yaw;   
} jy61p_angle_t;

typedef struct {
    float x;  
    float y;   
    float z; 
} jy61p_mag_t;

extern jy61p_accel_t jy61p_accel;
extern jy61p_gyro_t  jy61p_gyro;
extern jy61p_mag_t   jy61p_mag;
extern jy61p_angle_t jy61p_angle;
extern bool jy61p_data_updated;

void JY61P_Init(void);
void JY61P_GetData(jy61p_accel_t *accel, jy61p_gyro_t *gyro,
                   jy61p_angle_t *angle, jy61p_mag_t *mag);
void JY61P_CalibrateZero(void);
void JY61P_ResetParser(void);

#endif
