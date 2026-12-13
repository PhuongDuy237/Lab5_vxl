/*
 * uart_communication.c
 */

#include "uart_communication.h"
#include "main.h"
#include "command_parser.h"
#include "software_timer.h"
#include <stdio.h>

#define WAIT_RST 0
#define WAIT_OK  1

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

static uint8_t state = WAIT_RST;
static uint32_t adc_value = 0;

static void send_adc_packet(void) {
    char str[32];
    int len = sprintf(str, "\r\n!ADC=%lu#\r\n", adc_value);
    HAL_UART_Transmit(&huart2, (uint8_t *)str, len, 1000);
}

void uart_communiation_fsm(void) {
    switch (state) {
        case WAIT_RST:
            if (command_flag == 1) {
                command_flag = 0;
                if (command_data == CMD_RST) {
                    adc_value = HAL_ADC_GetValue(&hadc1);
                    send_adc_packet();
                    setTimer(0, 3000);
                    state = WAIT_OK;
                }
            }
            break;

        case WAIT_OK:
            if (command_flag == 1) {
                command_flag = 0;
                if (command_data == CMD_OK) {
                    setTimer(0, 0);
                    state = WAIT_RST;
                    break;
                }
            }
            if (timer_flag[0] == 1) {
                send_adc_packet();
                setTimer(0, 3000);
            }
            break;
    }
}
