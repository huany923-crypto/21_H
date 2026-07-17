/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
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

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)


#define CPUCLK_FREQ                                                     32000000



/* Defines for PWM_right */
#define PWM_right_INST                                                     TIMG7
#define PWM_right_INST_IRQHandler                               TIMG7_IRQHandler
#define PWM_right_INST_INT_IRQN                                 (TIMG7_INT_IRQn)
#define PWM_right_INST_CLK_FREQ                                          1000000
/* GPIO defines for channel 1 */
#define GPIO_PWM_right_C1_PORT                                             GPIOA
#define GPIO_PWM_right_C1_PIN                                     DL_GPIO_PIN_24
#define GPIO_PWM_right_C1_IOMUX                                  (IOMUX_PINCM54)
#define GPIO_PWM_right_C1_IOMUX_FUNC                 IOMUX_PINCM54_PF_TIMG7_CCP1
#define GPIO_PWM_right_C1_IDX                                DL_TIMER_CC_1_INDEX

/* Defines for PWM_left */
#define PWM_left_INST                                                      TIMA0
#define PWM_left_INST_IRQHandler                                TIMA0_IRQHandler
#define PWM_left_INST_INT_IRQN                                  (TIMA0_INT_IRQn)
#define PWM_left_INST_CLK_FREQ                                           1000000
/* GPIO defines for channel 3 */
#define GPIO_PWM_left_C3_PORT                                              GPIOA
#define GPIO_PWM_left_C3_PIN                                      DL_GPIO_PIN_12
#define GPIO_PWM_left_C3_IOMUX                                   (IOMUX_PINCM34)
#define GPIO_PWM_left_C3_IOMUX_FUNC                  IOMUX_PINCM34_PF_TIMA0_CCP3
#define GPIO_PWM_left_C3_IDX                                 DL_TIMER_CC_3_INDEX



/* Defines for TIMER_1ms */
#define TIMER_1ms_INST                                                   (TIMG0)
#define TIMER_1ms_INST_IRQHandler                               TIMG0_IRQHandler
#define TIMER_1ms_INST_INT_IRQN                                 (TIMG0_INT_IRQn)
#define TIMER_1ms_INST_LOAD_VALUE                                          (99U)



/* Defines for JY61P */
#define JY61P_INST                                                         UART0
#define JY61P_INST_FREQUENCY                                            32000000
#define JY61P_INST_IRQHandler                                   UART0_IRQHandler
#define JY61P_INST_INT_IRQN                                       UART0_INT_IRQn
#define GPIO_JY61P_RX_PORT                                                 GPIOA
#define GPIO_JY61P_TX_PORT                                                 GPIOA
#define GPIO_JY61P_RX_PIN                                          DL_GPIO_PIN_1
#define GPIO_JY61P_TX_PIN                                          DL_GPIO_PIN_0
#define GPIO_JY61P_IOMUX_RX                                       (IOMUX_PINCM2)
#define GPIO_JY61P_IOMUX_TX                                       (IOMUX_PINCM1)
#define GPIO_JY61P_IOMUX_RX_FUNC                        IOMUX_PINCM2_PF_UART0_RX
#define GPIO_JY61P_IOMUX_TX_FUNC                        IOMUX_PINCM1_PF_UART0_TX
#define JY61P_BAUD_RATE                                                   (9600)
#define JY61P_IBRD_32_MHZ_9600_BAUD                                        (208)
#define JY61P_FBRD_32_MHZ_9600_BAUD                                         (21)
/* Defines for K230 */
#define K230_INST                                                          UART1
#define K230_INST_FREQUENCY                                             32000000
#define K230_INST_IRQHandler                                    UART1_IRQHandler
#define K230_INST_INT_IRQN                                        UART1_INT_IRQn
#define GPIO_K230_RX_PORT                                                  GPIOB
#define GPIO_K230_TX_PORT                                                  GPIOB
#define GPIO_K230_RX_PIN                                           DL_GPIO_PIN_5
#define GPIO_K230_TX_PIN                                           DL_GPIO_PIN_4
#define GPIO_K230_IOMUX_RX                                       (IOMUX_PINCM18)
#define GPIO_K230_IOMUX_TX                                       (IOMUX_PINCM17)
#define GPIO_K230_IOMUX_RX_FUNC                        IOMUX_PINCM18_PF_UART1_RX
#define GPIO_K230_IOMUX_TX_FUNC                        IOMUX_PINCM17_PF_UART1_TX
#define K230_BAUD_RATE                                                  (115200)
#define K230_IBRD_32_MHZ_115200_BAUD                                        (17)
#define K230_FBRD_32_MHZ_115200_BAUD                                        (23)





/* Port definition for Pin Group Key0 */
#define Key0_PORT                                                        (GPIOB)

/* Defines for PIN_Key0: GPIOB.0 with pinCMx 12 on package pin 47 */
// groups represented: ["Key1","Key2","Encoder_left","Key0"]
// pins affected: ["PIN_Key1","PIN_Key2","PIN_left1","PIN_left2","PIN_Key0"]
#define GPIO_MULTIPLE_GPIOB_INT_IRQN                            (GPIOB_INT_IRQn)
#define GPIO_MULTIPLE_GPIOB_INT_IIDX            (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define Key0_PIN_Key0_IIDX                                   (DL_GPIO_IIDX_DIO0)
#define Key0_PIN_Key0_PIN                                        (DL_GPIO_PIN_0)
#define Key0_PIN_Key0_IOMUX                                      (IOMUX_PINCM12)
/* Port definition for Pin Group LED */
#define LED_PORT                                                         (GPIOB)

/* Defines for PIN_B: GPIOB.22 with pinCMx 50 on package pin 21 */
#define LED_PIN_B_PIN                                           (DL_GPIO_PIN_22)
#define LED_PIN_B_IOMUX                                          (IOMUX_PINCM50)
/* Port definition for Pin Group Key1 */
#define Key1_PORT                                                        (GPIOB)

/* Defines for PIN_Key1: GPIOB.1 with pinCMx 13 on package pin 48 */
#define Key1_PIN_Key1_IIDX                                   (DL_GPIO_IIDX_DIO1)
#define Key1_PIN_Key1_PIN                                        (DL_GPIO_PIN_1)
#define Key1_PIN_Key1_IOMUX                                      (IOMUX_PINCM13)
/* Port definition for Pin Group Key2 */
#define Key2_PORT                                                        (GPIOB)

/* Defines for PIN_Key2: GPIOB.21 with pinCMx 49 on package pin 20 */
#define Key2_PIN_Key2_IIDX                                  (DL_GPIO_IIDX_DIO21)
#define Key2_PIN_Key2_PIN                                       (DL_GPIO_PIN_21)
#define Key2_PIN_Key2_IOMUX                                      (IOMUX_PINCM49)
/* Port definition for Pin Group Key3 */
#define Key3_PORT                                                        (GPIOA)

/* Defines for PIN_Key3: GPIOA.30 with pinCMx 5 on package pin 37 */
// groups represented: ["Encoder_right","Key3"]
// pins affected: ["PIN_right1","PIN_right2","PIN_Key3"]
#define GPIO_MULTIPLE_GPIOA_INT_IRQN                            (GPIOA_INT_IRQn)
#define GPIO_MULTIPLE_GPIOA_INT_IIDX            (DL_INTERRUPT_GROUP1_IIDX_GPIOA)
#define Key3_PIN_Key3_IIDX                                  (DL_GPIO_IIDX_DIO30)
#define Key3_PIN_Key3_PIN                                       (DL_GPIO_PIN_30)
#define Key3_PIN_Key3_IOMUX                                       (IOMUX_PINCM5)
/* Port definition for Pin Group Moter_left1 */
#define Moter_left1_PORT                                                 (GPIOA)

/* Defines for left1: GPIOA.22 with pinCMx 47 on package pin 18 */
#define Moter_left1_left1_PIN                                   (DL_GPIO_PIN_22)
#define Moter_left1_left1_IOMUX                                  (IOMUX_PINCM47)
/* Port definition for Pin Group Moter_left2 */
#define Moter_left2_PORT                                                 (GPIOB)

/* Defines for left: GPIOB.20 with pinCMx 48 on package pin 19 */
#define Moter_left2_left_PIN                                    (DL_GPIO_PIN_20)
#define Moter_left2_left_IOMUX                                   (IOMUX_PINCM48)
/* Port definition for Pin Group OLED */
#define OLED_PORT                                                        (GPIOA)

/* Defines for SCL: GPIOA.27 with pinCMx 60 on package pin 31 */
#define OLED_SCL_PIN                                            (DL_GPIO_PIN_27)
#define OLED_SCL_IOMUX                                           (IOMUX_PINCM60)
/* Defines for SDA: GPIOA.26 with pinCMx 59 on package pin 30 */
#define OLED_SDA_PIN                                            (DL_GPIO_PIN_26)
#define OLED_SDA_IOMUX                                           (IOMUX_PINCM59)
/* Port definition for Pin Group Moter_right */
#define Moter_right_PORT                                                 (GPIOB)

/* Defines for right1: GPIOB.24 with pinCMx 52 on package pin 23 */
#define Moter_right_right1_PIN                                  (DL_GPIO_PIN_24)
#define Moter_right_right1_IOMUX                                 (IOMUX_PINCM52)
/* Defines for right2: GPIOB.25 with pinCMx 56 on package pin 27 */
#define Moter_right_right2_PIN                                  (DL_GPIO_PIN_25)
#define Moter_right_right2_IOMUX                                 (IOMUX_PINCM56)
/* Defines for PIN_1: GPIOA.10 with pinCMx 21 on package pin 56 */
#define gray_PIN_1_PORT                                                  (GPIOA)
#define gray_PIN_1_PIN                                          (DL_GPIO_PIN_10)
#define gray_PIN_1_IOMUX                                         (IOMUX_PINCM21)
/* Defines for PIN_2: GPIOA.11 with pinCMx 22 on package pin 57 */
#define gray_PIN_2_PORT                                                  (GPIOA)
#define gray_PIN_2_PIN                                          (DL_GPIO_PIN_11)
#define gray_PIN_2_IOMUX                                         (IOMUX_PINCM22)
/* Defines for PIN_3: GPIOB.13 with pinCMx 30 on package pin 1 */
#define gray_PIN_3_PORT                                                  (GPIOB)
#define gray_PIN_3_PIN                                          (DL_GPIO_PIN_13)
#define gray_PIN_3_IOMUX                                         (IOMUX_PINCM30)
/* Defines for PIN_4: GPIOA.9 with pinCMx 20 on package pin 55 */
#define gray_PIN_4_PORT                                                  (GPIOA)
#define gray_PIN_4_PIN                                           (DL_GPIO_PIN_9)
#define gray_PIN_4_IOMUX                                         (IOMUX_PINCM20)
/* Defines for PIN_5: GPIOB.7 with pinCMx 24 on package pin 59 */
#define gray_PIN_5_PORT                                                  (GPIOB)
#define gray_PIN_5_PIN                                           (DL_GPIO_PIN_7)
#define gray_PIN_5_IOMUX                                         (IOMUX_PINCM24)
/* Defines for PIN_6: GPIOB.19 with pinCMx 45 on package pin 16 */
#define gray_PIN_6_PORT                                                  (GPIOB)
#define gray_PIN_6_PIN                                          (DL_GPIO_PIN_19)
#define gray_PIN_6_IOMUX                                         (IOMUX_PINCM45)
/* Defines for PIN_7: GPIOA.8 with pinCMx 19 on package pin 54 */
#define gray_PIN_7_PORT                                                  (GPIOA)
#define gray_PIN_7_PIN                                           (DL_GPIO_PIN_8)
#define gray_PIN_7_IOMUX                                         (IOMUX_PINCM19)
/* Port definition for Pin Group Encoder_right */
#define Encoder_right_PORT                                               (GPIOA)

/* Defines for PIN_right1: GPIOA.14 with pinCMx 36 on package pin 7 */
#define Encoder_right_PIN_right1_IIDX                       (DL_GPIO_IIDX_DIO14)
#define Encoder_right_PIN_right1_PIN                            (DL_GPIO_PIN_14)
#define Encoder_right_PIN_right1_IOMUX                           (IOMUX_PINCM36)
/* Defines for PIN_right2: GPIOA.25 with pinCMx 55 on package pin 26 */
#define Encoder_right_PIN_right2_IIDX                       (DL_GPIO_IIDX_DIO25)
#define Encoder_right_PIN_right2_PIN                            (DL_GPIO_PIN_25)
#define Encoder_right_PIN_right2_IOMUX                           (IOMUX_PINCM55)
/* Port definition for Pin Group Encoder_left */
#define Encoder_left_PORT                                                (GPIOB)

/* Defines for PIN_left1: GPIOB.10 with pinCMx 27 on package pin 62 */
#define Encoder_left_PIN_left1_IIDX                         (DL_GPIO_IIDX_DIO10)
#define Encoder_left_PIN_left1_PIN                              (DL_GPIO_PIN_10)
#define Encoder_left_PIN_left1_IOMUX                             (IOMUX_PINCM27)
/* Defines for PIN_left2: GPIOB.11 with pinCMx 28 on package pin 63 */
#define Encoder_left_PIN_left2_IIDX                         (DL_GPIO_IIDX_DIO11)
#define Encoder_left_PIN_left2_PIN                              (DL_GPIO_PIN_11)
#define Encoder_left_PIN_left2_IOMUX                             (IOMUX_PINCM28)

/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_PWM_right_init(void);
void SYSCFG_DL_PWM_left_init(void);
void SYSCFG_DL_TIMER_1ms_init(void);
void SYSCFG_DL_JY61P_init(void);
void SYSCFG_DL_K230_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
