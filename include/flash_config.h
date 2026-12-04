#ifndef FLASH_CONFIG_H
#define FLASH_CONFIG_H

#define FLASH_SIZE          4096u   /* total bytes on the chip */
#define FLASH_SECTOR_SIZE   512u    /* bytes per erasable sector */
#define FLASH_SECTOR_COUNT  (FLASH_SIZE / FLASH_SECTOR_SIZE)

#define FLASH_ERASED_BYTE   0xFFu

#endif