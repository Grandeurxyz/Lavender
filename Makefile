CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -Werror -Iinclude

build/test_flash: src/flash.c tests/test_flash.c include/flash.h include/flash_config.h
	mkdir -p build
	$(CC) $(CFLAGS) src/flash.c tests/test_flash.c -o build/test_flash

test: build/test_flash
	./build/test_flash

clean:
	rm -rf build

.PHONY: test clean