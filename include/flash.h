#ifndef FLASH_H
#define FLASH_H
#include "flash_config.h"
#include <stdint.h>
#include <stddef.h>

void flash_init(void);
int  flash_read(uint32_t addr, uint8_t *out, size_t len);
int  flash_program(uint32_t addr, const uint8_t *data, size_t len);
int  flash_erase(uint32_t sector);
int  flash_get_erase_count(uint32_t sector, uint32_t *count);


#endif