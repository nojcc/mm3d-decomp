/* armcc 5.04 b82 matched TU. */
/* FUN_00107e50 (0x107E50): calls FUN_00112ff0 with its three arguments and a zeroed 12-byte block. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk107E50Block {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
} Unk107E50Block;

extern "C" {

s32 FUN_00112ff0(void* a, void* b, void* c, Unk107E50Block* block); // 0x112FF0

s32 FUN_00107e50(void* a, void* b, void* c) {
    Unk107E50Block block = { 0, 0, 0 };

    return FUN_00112ff0(a, b, c, &block);
}
}
