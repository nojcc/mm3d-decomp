/* armcc 5.04 b82 matched TU. */
/* FUN_001939f4 (0x1939F4): hands its first three arguments and the rest as a va_list to FUN_001bdfc4. Written from the
 * game's code. */
#include "global.h"
#include <stdarg.h>

extern "C" {

void FUN_001bdfc4(void* a, void* b, const char* fmt, va_list args); // 0x1BDFC4

void FUN_001939f4(void* a, void* b, const char* fmt, ...) {
    va_list args;

    va_start(args, fmt);
    FUN_001bdfc4(a, b, fmt, args);
    va_end(args);
}
}
