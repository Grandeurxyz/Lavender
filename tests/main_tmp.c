#include <stdio.h>
#include "flash.h"

int main(void)
{
    uint8_t zero = 0x00, out;
    uint32_t c0, c1;

    flash_init();

    flash_program(0, &zero, 1);                  /* sector 0 */
    flash_program(FLASH_SECTOR_SIZE, &zero, 1);  /* sector 1 */

    flash_read(0, &out, 1);
    printf("addr 0   before erase: %02X\n", out);
    flash_read(FLASH_SECTOR_SIZE, &out, 1);
    printf("addr 512 before erase: %02X\n", out);

    printf("erase sector 0 -> %d\n", flash_erase(0));

    flash_read(0, &out, 1);
    printf("addr 0   after erase:  %02X\n", out);
    flash_read(FLASH_SECTOR_SIZE, &out, 1);
    printf("addr 512 after erase:  %02X\n", out);

    flash_get_erase_count(0, &c0);
    flash_get_erase_count(1, &c1);
    printf("erase counts: sector0=%u sector1=%u\n", (unsigned)c0, (unsigned)c1);

    printf("erase sector 8 -> %d\n", flash_erase(8));
    return 0;
}