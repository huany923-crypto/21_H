#include "ti_msp_dl_config.h"
#include "PID.h"
#include "tb6612.h"

#define SPEED  40

uint16_t crossroads = 0;
uint16_t blackCount =0 ;
uint16_t Count = 0;
uint16_t pins = 0;
uint16_t Err = 0;
uint8_t last_pins = 0;

void gray(void)
{
	 pins = 0;
    if (DL_GPIO_readPins(gray_PIN_1_PORT, gray_PIN_1_PIN)) {pins |= 0x01;blackCount++;}
    if (DL_GPIO_readPins(gray_PIN_2_PORT, gray_PIN_2_PIN)) {pins |= 0x02;blackCount++;}
    if (DL_GPIO_readPins(gray_PIN_3_PORT, gray_PIN_3_PIN)) {pins |= 0x04;blackCount++;}
    if (DL_GPIO_readPins(gray_PIN_4_PORT, gray_PIN_4_PIN)) {pins |= 0x08;blackCount++;}
    if (DL_GPIO_readPins(gray_PIN_5_PORT, gray_PIN_5_PIN)) {pins |= 0x10;blackCount++;}
    if (DL_GPIO_readPins(gray_PIN_6_PORT, gray_PIN_6_PIN)) {pins |= 0x20;blackCount++;}
    if (DL_GPIO_readPins(gray_PIN_7_PORT, gray_PIN_7_PIN)) {pins |= 0x40;blackCount++;}
		Count=blackCount;
		blackCount=0;
		if(pins == 0x7F && last_pins != pins)
  {
    crossroads++;
	}
	last_pins = pins;
		switch (pins) 
	{
//        case 0:  Err = 0;  break;      // 0000000
        case 1:  Err = 6;  break;      // 0000001
        case 3:  Err = 5;  break;      // 0000011
        case 2:  Err = 4;  break;      // 0000010
        case 6:  Err = 3;  break;      // 0000110
        case 4:  Err = 2;  break;      // 0000100
        case 12: Err = 1;  break;      // 0001100
        case 8:  Err = 0;  break;      // 0001000
        case 24: Err = -1; break;      // 0011000
        case 16: Err = -2; break;      // 0010000
        case 48: Err = -3; break;      // 0110000
        case 32: Err = -4; break;      // 0100000
        case 96: Err = -5; break;      // 1100000
        case 64: Err = -6; break;      // 1000000
        default: break;
    }
		PID_set_speed(SPEED-Err, SPEED+Err);
		if (pins == 0x00)
		{
        Stop();
    }
}

//#include "ti_msp_dl_config.h"
//#include "Gray.h"
//int val;
//int current_val,pre_val;	
//int Gray_flag=0;
//int16_t Err;

//void Gray_Tick(void)
//{
//    // ?? 7 ??????,??? 7 ???
//    val = ((DL_GPIO_readPins(Gray_L3_PORT, Gray_L3_PIN)) << 6) |
//          ((DL_GPIO_readPins(Gray_L2_PORT, Gray_L2_PIN) ) << 5) |
//          ((DL_GPIO_readPins(Gray_L1_PORT, Gray_L1_PIN) ) << 4) |
//          ((DL_GPIO_readPins(Gray_M_PORT, Gray_M_PIN) ) << 3) |
//          ((DL_GPIO_readPins(Gray_R1_PORT, Gray_R1_PIN) ) << 2) |
//          ((DL_GPIO_readPins(Gray_R2_PORT, Gray_R2_PIN) ) << 1) |
//          ((DL_GPIO_readPins(Gray_R3_PORT, Gray_R3_PIN) ) << 0);
//    pre_val = current_val;
//    current_val = val;
//    if (pre_val != 0 && current_val == 0) 
//	{
//        Gray_flag = 2;   // ????
//    } 
//	else if (pre_val == 0 && current_val != 0)
//	{
//        Gray_flag = 1;   // ????
//    }
//    // ??????????????? Err
//    switch (val) 
//	{
//        case 0:  Err = 0;   break;      // 0000000
//        case 1:  Err = 600; break;      // 0000001
//        case 3:  Err = 500; break;      // 0000011
//        case 2:  Err = 400; break;      // 0000010
//        case 6:  Err = 300; break;      // 0000110
//        case 4:  Err = 200; break;      // 0000100
//        case 12: Err = 100; break;      // 0001100
//        case 8:  Err = 0;   break;      // 0001000
//        case 24: Err = -100; break;     // 0011000
//        case 16: Err = -200; break;     // 0010000
//        case 48: Err = -300; break;     // 0110000
//        case 32: Err = -400; break;     // 0100000
//        case 96: Err = -500; break;     // 1100000
//        case 64: Err = -600; break;     // 1000000
//        default: break;
//    }
//}
