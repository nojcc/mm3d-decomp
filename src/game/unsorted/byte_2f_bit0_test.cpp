/* armcc 5.04 b82 matched TU. */
/* FUN_00508fa8 (0x508FA8): returns 0 unless bit 0 of the byte at +0x2F of its third argument is set, and otherwise
 * whether FUN_004a7b1c gives a value other than 0 for its +0x40, its fourth and fifth arguments. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk508FA8 {
    /* 0x0 */ char unk_0[0x2F];
    /* 0x2F */ u8 unk_2F;
    /* 0x30 */ char unk_30[0x10];
    /* 0x40 */ u32 unk_40;
} Unk508FA8;

extern "C" {

s32 FUN_004a7b1c(u32* p, void* d, void* e); // 0x4A7B1C

s32 FUN_00508fa8(void* a, void* b, Unk508FA8* c, void* d, void* e) {
    if (!(c->unk_2F & 1)) {
        return 0;
    }
    return FUN_004a7b1c(&c->unk_40, d, e) != 0;
}
}
