#include <stdint.h>
#include <string.h>
#include "flash.h"

static uint8_t g_mem[FLASH_SIZE];

void flash_init(void)
{
    memset(g_mem, FLASH_ERASED_BYTE, sizeof g_mem);
}