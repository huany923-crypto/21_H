#include "ti_msp_dl_config.h"
#include <ti/driverlib/dl_gpio.h>
#include "Encoder.h"

volatile int32_t g_rightencoderCount = 0;
volatile int32_t g_leftencoderCount  = 0;

volatile int32_t g_rightspeed = 0;
volatile int32_t g_leftspeed  = 0;

static int32_t g_rightlastCount = 0;
static int32_t g_leftlastCount  = 0;

void Encoder_Init(void)
{
    g_rightencoderCount = 0;
    g_leftencoderCount  = 0;
    g_rightlastCount    = 0;
    g_leftlastCount     = 0;

    DL_GPIO_clearInterruptStatus(GPIOA, Encoder_right_PIN_right1_PIN | Encoder_right_PIN_right2_PIN);
    DL_GPIO_clearInterruptStatus(GPIOB, Encoder_left_PIN_left1_PIN  | Encoder_left_PIN_left2_PIN);

    DL_GPIO_enableInterrupt(GPIOA, Encoder_right_PIN_right1_PIN | Encoder_right_PIN_right2_PIN);
    DL_GPIO_enableInterrupt(GPIOB, Encoder_left_PIN_left1_PIN  | Encoder_left_PIN_left2_PIN);

    NVIC_EnableIRQ(GPIOA_INT_IRQn);
    NVIC_EnableIRQ(GPIOB_INT_IRQn);
}

int32_t Get_right_speed(void)
{
    int32_t current = g_rightencoderCount;
    g_rightspeed = g_rightlastCount - current;
    g_rightlastCount = current;
    return g_rightspeed;
}

int32_t Get_left_speed(void)
{
    int32_t current = g_leftencoderCount;
    g_leftspeed = current - g_leftlastCount;
    g_leftlastCount = current;
    return g_leftspeed;
}

void Encoder_right_IRQHandler(void)
{
    uint32_t pinMask = Encoder_right_PIN_right1_PIN | Encoder_right_PIN_right2_PIN;
    uint32_t status = DL_GPIO_getEnabledInterruptStatus(GPIOA, pinMask);
    DL_GPIO_clearInterruptStatus(GPIOA, status);

    if (status & pinMask) {
        uint8_t a = DL_GPIO_readPins(GPIOA, Encoder_right_PIN_right1_PIN) ? 1 : 0;
        uint8_t b = DL_GPIO_readPins(GPIOA, Encoder_right_PIN_right2_PIN) ? 1 : 0;
        uint8_t ab = (a << 1) | b;
        static uint8_t last_ab = 0xFF;
        static const int8_t table[4][4] = {
            {0, 1, -1, 0},
            {-1, 0, 0, 1},
            {1, 0, 0, -1},
            {0, -1, 1, 0}
        };
        if (last_ab != 0xFF) {
            g_rightencoderCount += table[last_ab][ab];
        }
        last_ab = ab;
    }
}

void Encoder_left_IRQHandler(void)
{
    uint32_t pinMask = Encoder_left_PIN_left1_PIN | Encoder_left_PIN_left2_PIN;
    uint32_t status = DL_GPIO_getEnabledInterruptStatus(GPIOB, pinMask);
    DL_GPIO_clearInterruptStatus(GPIOB, status);

    if (status & pinMask) {
        uint8_t a = DL_GPIO_readPins(GPIOB, Encoder_left_PIN_left1_PIN) ? 1 : 0;
        uint8_t b = DL_GPIO_readPins(GPIOB, Encoder_left_PIN_left2_PIN) ? 1 : 0;
        uint8_t ab = (a << 1) | b; 

        static uint8_t last_ab = 0xFF;
        static const int8_t table[4][4] = {
            {0, 1, -1, 0},
            {-1, 0, 0, 1},
            {1, 0, 0, -1},
            {0, -1, 1, 0}
        };

        if (last_ab != 0xFF) {
            g_leftencoderCount += table[last_ab][ab];
        }
        last_ab = ab;
    }
}
