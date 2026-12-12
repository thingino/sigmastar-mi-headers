# sigmastar-mi-headers

C headers describing the binary interface of the MI 3.0 media libraries
shipped for the SigmaStar Infinity6C SoC family (`libmi_sys.so`,
`libmi_sensor.so`, `libmi_vif.so`, `libmi_isp.so`, `libmi_scl.so`,
`libmi_venc.so`, `libmi_rgn.so`, `libmi_ai.so`). They let a program that loads
those libraries at run time pass them correctly laid-out structures.

The headers declare types and constants only: no functions, no loading code.
They are MIT-licensed (see [LICENSE](LICENSE)).

## Layout

| Header | Module |
|---|---|
| `infinity6c/mi3_common.h` | shared geometry, pixel formats, compression, module ids |
| `infinity6c/mi3_sys.h` | SYS: version, channel-port binding, memory pools |
| `infinity6c/mi3_sensor.h` | sensor pads; the HDR, interface, Bayer, precision and clock-edge enums |
| `infinity6c/mi3_vif.h` | video input |
| `infinity6c/mi3_isp.h` | image signal processor, and the sizes and offsets of its tuning blocks |
| `infinity6c/mi3_scl.h` | scaler |
| `infinity6c/mi3_venc.h` | video encoder |
| `infinity6c/mi3_rgn.h` | regions (OSD and covers) |
| `infinity6c/mi3_ai.h` | audio input |

Every name carries the `mi3_` (types) or `MI3_` (constants) prefix. The type
names are this project's own; field and enumerator names follow the names MI's
interface gives them, in snake_case.

## Use

Point a build's `SIGMASTAR_HEADERS` variable at a checkout of this repository
and put `$(SIGMASTAR_HEADERS)/infinity6c` on the include path:

```make
SIGMASTAR_HEADERS ?= /path/to/sigmastar-mi-headers
CFLAGS += -I$(SIGMASTAR_HEADERS)/infinity6c
```

```c
#include "mi3_venc.h"
```

## How it was made

The layouts were taken from the interface the shipped libraries use on their
target (ARM EABI, little-endian, 32-bit pointers, unsigned `char`): each
structure's size and each field's offset was measured, and checked against the
libraries' own interface definition for the same release family.

## Checks

`make check` compiles `tests/abi.c`, which holds a `_Static_assert` for the
size of every structure, the offset of every field, the value of every
enumerator and of every interface constant, with
`arm-linux-gnueabihf-gcc -std=c11 -Wall -Werror`. When the host compiler can
build 32-bit code (`cc -m32`), the file is compiled there as well; otherwise
that step is skipped. Structures that hold a pointer are checked on any
32-bit build and skipped on a 64-bit one.

A tree that uses these headers can run the same asserts with its own
compiler, so a layout slip fails its build:

```sh
make -C "$SIGMASTAR_HEADERS" abi-check CC=arm-linux-gnueabihf-gcc
```

Enumerations list only the values in use; a few types MI declares as
enumerations are plain `uint32_t` here, holding MI's values.

Code is formatted with `clang-format` and the repository's `.clang-format`.
