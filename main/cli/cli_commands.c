#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "cli_utils.h"
#include <string.h>
#include <ctype.h>

#define MAX_TASKS 16

extern void cli_print(const char *fmt, ...);

static void cmd_readmem(const char *args)
{
    if (!args || strlen(args) < 3) {
        cli_print("Usage: readmem <addr> <len>\r\n");
        return;
    }

    uint32_t addr = 0;
    int len = 0;

    // Parse: addr in hex, len in decimal
    if (sscanf(args, "%lx %d", &addr, &len) != 2) {
        cli_print("Invalid format. Use: readmem <addr> <len>\r\n");
        return;
    }

    if (len <= 0 || len > 256) {
        cli_print("Error: length must be 1 to 256\r\n");
        return;
    }

    uint8_t *ptr = (uint8_t *)addr;

    cli_print("Dumping memory at 0x%08X (%d bytes):\r\n", addr, len);
    for (int i = 0; i < len; i += 16) {
        cli_print("0x%08X: ", (uint32_t)(ptr + i));
        for (int j = 0; j < 16 && (i + j) < len; j++) {
            cli_print("%02X ", ptr[i + j]);
        }

        cli_print("  ");
        for (int j = 0; j < 16 && (i + j) < len; j++) {
            char c = ptr[i + j];
            cli_print("%c", (isprint(c) ? c : '.'));
        }
        cli_print("\r\n");
    }
}

static void cmd_help()
{
    cli_print("Available commands:\r\n");
    cli_print("  help      - Show this help message\r\n");
    cli_print("  tasklist  - Show FreeRTOS task info\r\n");
    cli_print("  heap      - Show heap usage\r\n");
}

static void cmd_tasklist()
{
#if (configUSE_STATS_FORMATTING_FUNCTIONS == 1)
    char *buf = pvPortMalloc(1024);
    if (buf) {
        cli_print("Task Name     State   Prio Stack #\r\n");
        cli_print("****************************************\r\n");
        vTaskList(buf);
        cli_print("%s\r\n", buf);
        vPortFree(buf);
    } else {
        cli_print("Error: Could not allocate memory\r\n");
    }
#else
    cli_print("vTaskList() not enabled. Set configUSE_STATS_FORMATTING_FUNCTIONS = 1\r\n");
#endif
}

static void cmd_heap()
{
    size_t free_heap = xPortGetFreeHeapSize();
    size_t min_free_heap = xPortGetMinimumEverFreeHeapSize();
    cli_print("Current Free Heap: %d bytes\r\n", free_heap);
    cli_print("Minimum Ever Free Heap: %d bytes\r\n", min_free_heap);
}

void cli_process_command(const char *cmd)
{
    if (strcmp(cmd, "help") == 0) {
        cmd_help();
    } else if (strcmp(cmd, "tasklist") == 0) {
        cmd_tasklist();
    } else if (strcmp(cmd, "heap") == 0) {
        cmd_heap();
    } else if (strncmp(cmd, "readmem", 7) == 0) {
    cmd_readmem(cmd + 8);  // skip "readmem "
    } else {
        cli_print("Unknown command: %s\r\n", cmd);
    }

}
