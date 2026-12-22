/* armcc 5.04 b82 matched TU. */
/* FUN_00603c64 (0x603C64): calls FUN_00603cb4 with its first argument, 0, its second and its third, or a buffer of
 * its own when the third is NULL. FUN_00603c8c (0x603C8C): calls FUN_00603cb4 with its first argument, 1, its second
 * and its third, or a buffer of its own when the third is NULL. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00603cb4(void* a, s32 b, void* c, void* out); // 0x603CB4

void FUN_00603c64(void* a, void* b, void* out) {
    u32 buffer[5];

    if (out == NULL) {
        out = buffer;
    }
    FUN_00603cb4(a, 0, b, out);
}

void FUN_00603cb4(void* a, s32 b, void* c, void* out); // 0x603CB4

void FUN_00603c8c(void* a, void* b, void* out) {
    u32 buffer[5];

    if (out == NULL) {
        out = buffer;
    }
    FUN_00603cb4(a, 1, b, out);
}
}
