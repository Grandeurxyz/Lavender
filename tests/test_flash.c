#include <stdio.h>
#include <string.h>
#include "flash.h"

static int g_checks = 0;
static int g_failed = 0;

#define CHECK(cond)                                                  \
    do {                                                             \
        g_checks++;                                                  \
        if (!(cond)) {                                               \
            g_failed++;                                              \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);   \
        }                                                            \
    } while (0)


static void test_fresh_flash_is_erased(void)
{
    uint8_t buf[FLASH_SIZE];
    flash_init();
    CHECK(flash_read(0, buf, FLASH_SIZE) == 0);
    for (size_t i = 0; i < FLASH_SIZE; i++) {
        CHECK(buf[i] == 0xFF);
    }
}

static void test_program_and_read_back(void)
{
    uint8_t in[4] = {0xDE, 0xAD, 0xBE, 0xEF};
    uint8_t out[4];
    flash_init();
    CHECK(flash_program(10, in, 4) == 0);
    CHECK(flash_read(10, out, 4) == 0);
    CHECK(memcmp(in, out, 4) == 0);
}

static void test_cannot_flip_zero_to_one(void)
{
    uint8_t a = 0x30, b = 0xFF, out;
    flash_init();
    CHECK(flash_program(0, &a, 1) == 0);
    CHECK(flash_program(0, &b, 1) == -1);   /* must be rejected */
    flash_read(0, &out, 1);
    CHECK(out == 0x30);                     /* and must change nothing */
}


int main(void)
{
    test_fresh_flash_is_erased();
    test_program_and_read_back();
    test_cannot_flip_zero_to_one();

    printf("%d checks, %d failed\n", g_checks, g_failed);
    return g_failed ? 1 : 0;
}