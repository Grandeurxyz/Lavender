#include <stdint.h>
#include <string.h>
#include "flash.h"

static uint8_t g_mem[FLASH_SIZE];
static uint32_t g_erase_count[FLASH_SECTOR_COUNT];

void flash_init(void){
  
    memset(g_mem, FLASH_ERASED_BYTE, sizeof g_mem);
    memset(g_erase_count, 0, sizeof g_erase_count);
}


int flash_read(uint32_t addr, uint8_t *out, size_t len){
    {
    if (out == NULL) {
        return -1;
    }
    if (addr > FLASH_SIZE || len > FLASH_SIZE - addr) {
        return -1;
    }
    memcpy(out, &g_mem[addr], len);
    return 0;
}
}


int flash_program(uint32_t addr, const uint8_t *data, size_t len)
{
    if (data == NULL) {
        return -1;
    }
    if (addr > FLASH_SIZE || len > FLASH_SIZE - addr) {
        return -1;
    }

    /* Pass 1: validate, change nothing */
    for (size_t i = 0; i < len; i++) {
        if ((uint8_t)(g_mem[addr + i] & data[i]) != data[i]) {
            return -1;
        }
    }

    /* Pass 2: commit */
    for (size_t i = 0; i < len; i++) {
        g_mem[addr + i] &= data[i];
    }

    return 0;
}


int flash_erase(uint32_t sector)
{
    if (sector >= FLASH_SECTOR_COUNT) {
        return -1;
    }
    memset(&g_mem[sector * FLASH_SECTOR_SIZE], FLASH_ERASED_BYTE, FLASH_SECTOR_SIZE);
    g_erase_count[sector]++;
    return 0;
}

int flash_get_erase_count(uint32_t sector, uint32_t *count)
{
    if (count == NULL || sector >= FLASH_SECTOR_COUNT) {
        return -1;
    }
    *count = g_erase_count[sector];
    return 0;
}