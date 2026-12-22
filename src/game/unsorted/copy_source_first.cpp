/* armcc 5.04 b82 matched TU. */
/* FUN_0030008c (0x30008C): copies n bytes from src to dst, with the source first. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0030008c(const void* src, void* dst, size_t n) {
    memcpy(dst, src, n);
}
}
