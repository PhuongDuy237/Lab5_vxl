/*
 * command_parser.c
 */

#include "command_parser.h"
#include <string.h>

#define PARSER_IDLE 0
#define PARSER_READ 1

uint8_t temp = 0;
uint8_t buffer[MAX_BUFFER_SIZE];
uint8_t index_buffer = 0;
uint8_t buffer_flag = 0;

uint8_t command_flag = 0;
uint8_t command_data = CMD_NONE;

static uint8_t read_index = 0;
static uint8_t state = PARSER_IDLE;
static char cmd[MAX_BUFFER_SIZE];
static uint8_t cmd_len = 0;

void command_parser_fsm(void) {
    while (read_index != index_buffer) {
        uint8_t c = buffer[read_index++];
        if (read_index == MAX_BUFFER_SIZE) read_index = 0;

        if (c == '!') {
            cmd_len = 0;
            state = PARSER_READ;
        } else if (state == PARSER_READ) {
            if (c == '#') {
                cmd[cmd_len] = '\0';
                if (strcmp(cmd, "RST") == 0) {
                    command_data = CMD_RST;
                    command_flag = 1;
                } else if (strcmp(cmd, "OK") == 0) {
                    command_data = CMD_OK;
                    command_flag = 1;
                }
                state = PARSER_IDLE;
            } else if (cmd_len < MAX_BUFFER_SIZE - 1) {
                cmd[cmd_len++] = (char)c;
            } else {
                state = PARSER_IDLE;
            }
        }
    }
}
