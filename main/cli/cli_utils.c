#include <stdarg.h>
#include <stdio.h>
#include "driver/uart.h"

void cli_print(const char *fmt, ...)
{
    char buf[256];
    va_list args;
    va_start(args, fmt);
    int len = vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    uart_write_bytes(UART_NUM_0, buf, len);
}
