#include <string.h>
#include <stdio.h>
#include "driver/uart.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define UART_PORT_NUM      UART_NUM_0
#define UART_BUF_SIZE      1024
#define INPUT_BUF_SIZE     128

static char input_buf[INPUT_BUF_SIZE];
static int input_index = 0;

void cli_process_command(const char *cmd);
void cli_task(void *);
// Called from main app to start CLI task
void cli_start()
{
    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    };
    uart_param_config(UART_PORT_NUM, &uart_config);
    uart_driver_install(UART_PORT_NUM, UART_BUF_SIZE, 0, 0, NULL, 0);

    xTaskCreate(cli_task, "cli_task", 4096, NULL, 5, NULL);
}

void cli_task(void *param)
{
    uint8_t ch;
    while (1) {
        int len = uart_read_bytes(UART_PORT_NUM, &ch, 1, pdMS_TO_TICKS(10));
        if (len > 0) {
            if (ch == '\r' || ch == '\n') {
                uart_write_bytes(UART_PORT_NUM, "\r\n", 2);
                input_buf[input_index] = '\0';
                cli_process_command(input_buf);
                input_index = 0;
            } else if (ch == 0x08 || ch == 0x7F) { // Backspace
                if (input_index > 0) {
                    input_index--;
                    uart_write_bytes(UART_PORT_NUM, "\b \b", 3);
                }
            } else if (input_index < INPUT_BUF_SIZE - 1) {
                input_buf[input_index++] = ch;
                uart_write_bytes(UART_PORT_NUM, (const char *)&ch, 1);
            }
        }
    }
}
