# Layout checks for the headers. `make check` compiles tests/abi.c, whose
# _Static_asserts hold every structure size and field offset, for the ARM
# target and, when the host compiler can build 32-bit code, for the host too.

CROSS_CC ?= arm-linux-gnueabihf-gcc
HOST_CC ?= cc
CHECK_FLAGS := -std=c11 -Wall -Werror -Iinfinity6c

HEADERS := $(wildcard infinity6c/*.h)

.PHONY: all check check-arm check-host32 abi-check

all: check

check: check-arm check-host32

check-arm: tests/abi.c $(HEADERS)
	$(CROSS_CC) $(CHECK_FLAGS) -c tests/abi.c -o /dev/null

# tests/abi.c needs only the compiler's own <stddef.h> and <stdint.h>, so it
# is built freestanding: no 32-bit C library is needed. Skipped without a word
# when the host compiler cannot build 32-bit code at all.
check-host32: tests/abi.c $(HEADERS)
	@if printf '#include <stddef.h>\n#include <stdint.h>\n' | \
		$(HOST_CC) -m32 -ffreestanding -x c -fsyntax-only - >/dev/null 2>&1; then \
		echo "$(HOST_CC) -m32 -ffreestanding $(CHECK_FLAGS) -c tests/abi.c -o /dev/null"; \
		$(HOST_CC) -m32 -ffreestanding $(CHECK_FLAGS) -c tests/abi.c -o /dev/null; \
	fi

# For a tree that uses these headers: run the layout asserts with its own
# compiler, as in `make -C <this repo> abi-check CC=<target compiler>`.
abi-check:
	$(CC) -std=c11 -fsyntax-only -Iinfinity6c tests/abi.c
