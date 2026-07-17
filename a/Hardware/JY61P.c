#include "JY61P.h"
#include "ti_msp_dl_config.h"
#include "delay.h"
#include <string.h>

jy61p_accel_t jy61p_accel = {0};
jy61p_gyro_t  jy61p_gyro  = {0};
jy61p_angle_t jy61p_angle = {0};
jy61p_mag_t   jy61p_mag   = {0};
bool jy61p_data_updated = false;

static float zero_roll  = 0.0f;
static float zero_pitch = 0.0f;
static float zero_yaw   = 0.0f;
static bool is_calibrated = false;

typedef enum {
    STATE_HEADER1,
    STATE_HEADER2,
    STATE_DATA,
    STATE_CHECKSUM
} rx_state_t;

static rx_state_t rx_state = STATE_HEADER1;
static uint8_t rx_buffer[8];
static uint8_t rx_index = 0;
static uint8_t current_type = 0;

static void parse_packet(uint8_t type, const uint8_t *data, uint8_t checksum);
static void process_byte(uint8_t byte);

static void process_byte(uint8_t byte) {
    switch (rx_state) {
        case STATE_HEADER1:
            if (byte == 0x55) {
                rx_state = STATE_HEADER2;
            }
            break;
        case STATE_HEADER2:
            current_type = byte;
            rx_index = 0;
            rx_state = STATE_DATA;
            break;
        case STATE_DATA:
            rx_buffer[rx_index++] = byte;
            if (rx_index >= 8) {
                rx_state = STATE_CHECKSUM;
            }
            break;
        case STATE_CHECKSUM: {
            uint8_t sum = 0x55 + current_type;
            for (uint8_t i = 0; i < 8; i++) {
                sum += rx_buffer[i];
            }
            if (sum == byte) {
                parse_packet(current_type, rx_buffer, byte);
                jy61p_data_updated = true;
            }
            rx_state = STATE_HEADER1;
            break;
        }
        default:
            rx_state = STATE_HEADER1;
            break;
    }
}

static void parse_packet(uint8_t type, const uint8_t *data, uint8_t checksum) {
    int16_t raw[4];
    for (int i = 0; i < 4; i++) {
        raw[i] = (int16_t)((data[2*i + 1] << 8) | data[2*i]);
    }

    switch (type) {
        case JY61P_PACKET_ACCEL:

            jy61p_accel.x = raw[0] / 32768.0f * 16.0f;
            jy61p_accel.y = raw[1] / 32768.0f * 16.0f;
            jy61p_accel.z = raw[2] / 32768.0f * 16.0f;
            break;

        case JY61P_PACKET_GYRO:

            jy61p_gyro.x = raw[0] / 32768.0f * 2000.0f;
            jy61p_gyro.y = raw[1] / 32768.0f * 2000.0f;
            jy61p_gyro.z = raw[2] / 32768.0f * 2000.0f;
            break;

        case JY61P_PACKET_ANGLE:
            {
                float roll_raw  = raw[0] / 32768.0f * 180.0f;
                float pitch_raw = raw[1] / 32768.0f * 180.0f;
                float yaw_raw   = raw[2] / 32768.0f * 180.0f;

                if (is_calibrated) {
                    jy61p_angle.roll  = roll_raw  - zero_roll;
                    jy61p_angle.pitch = pitch_raw - zero_pitch;
                    jy61p_angle.yaw   = yaw_raw   - zero_yaw;
                } else {
                    jy61p_angle.roll  = roll_raw;
                    jy61p_angle.pitch = pitch_raw;
                    jy61p_angle.yaw   = yaw_raw;
                }
            }
            break;

        case JY61P_PACKET_MAG:
            jy61p_mag.x = raw[0];
            jy61p_mag.y = raw[1];
            jy61p_mag.z = raw[2];
            break;

        default:
            break;
    }
}

void UART0_IRQHandler(void) {
    uint32_t status = DL_UART_getEnabledInterruptStatus(UART0,
                        DL_UART_INTERRUPT_RX |
                        DL_UART_INTERRUPT_OVERRUN_ERROR);

    if (status & DL_UART_INTERRUPT_RX) {
        while (!DL_UART_isRXFIFOEmpty(UART0)) {
            uint8_t byte = DL_UART_receiveData(UART0);
            process_byte(byte);
        }
        DL_UART_clearInterruptStatus(UART0, DL_UART_INTERRUPT_RX);
    }

    if (status & DL_UART_INTERRUPT_OVERRUN_ERROR) {
        (void)DL_UART_receiveData(UART0);
        DL_UART_clearInterruptStatus(UART0, DL_UART_INTERRUPT_OVERRUN_ERROR);
        JY61P_ResetParser();
    }
}

void JY61P_Init(void) {

    DL_UART_enableInterrupt(JY61P_INST,
        DL_UART_INTERRUPT_RX |
        DL_UART_INTERRUPT_OVERRUN_ERROR);
    NVIC_EnableIRQ(JY61P_INST_INT_IRQN);

    JY61P_ResetParser();

    const char *cmd = "AT+OUTPUT=55\r\n";
    while (*cmd) {
        DL_UART_transmitData(UART0, *cmd++);
        Delay_us(1000);
    }
    Delay_ms(200);

    is_calibrated = false;
}

void JY61P_GetData(jy61p_accel_t *accel, jy61p_gyro_t *gyro,
                   jy61p_angle_t *angle, jy61p_mag_t *mag) {
    if (accel) *accel = jy61p_accel;
    if (gyro)  *gyro  = jy61p_gyro;
    if (angle) *angle = jy61p_angle;
    if (mag)   *mag   = jy61p_mag;
    jy61p_data_updated = false;
}

void JY61P_CalibrateZero(void) {
    const int SAMPLE_COUNT = 20;
    float sum_roll = 0, sum_pitch = 0, sum_yaw = 0;
    int valid = 0;

    for (int i = 0; i < SAMPLE_COUNT * 3; i++) {
        if (jy61p_data_updated) {
            jy61p_angle_t temp;
            JY61P_GetData(NULL, NULL, &temp, NULL);
            sum_roll  += temp.roll;
            sum_pitch += temp.pitch;
            sum_yaw   += temp.yaw;
            valid++;
            if (valid >= SAMPLE_COUNT) break;
        }
//        Delay_ms(5);
    }

    if (valid > 0) {
        zero_roll  = sum_roll  / valid;
        zero_pitch = sum_pitch / valid;
        zero_yaw   = sum_yaw   / valid;
        is_calibrated = true;
    }
}

void JY61P_ResetParser(void) {
    rx_state = STATE_HEADER1;
    rx_index = 0;
    current_type = 0;
}
