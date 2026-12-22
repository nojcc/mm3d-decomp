/* armcc 5.04 b82 matched TU. */
/* FUN_00180404 (0x180404): returns 0 when the byte at +0x98 is 0, and otherwise what FUN_00146004 returns for
 * +0x114. FUN_001c677c (0x1C677C): returns 0 when the byte at +0x98 is 0, and otherwise what FUN_001cdc6c returns
 * for +0x114 and its argument. Written from the game's code. */
#include "global.h"

typedef struct Unk180404 {
    /* 0x0 */ char unk_0[0x98];
    /* 0x98 */ u8 unk_98;
    /* 0x99 */ char unk_99[0x7B];
    /* 0x114 */ u32 unk_114;
} Unk180404;

extern "C" {

s32 FUN_00146004(u32* p); // 0x146004

s32 FUN_00180404(Unk180404* self) {
    if (self->unk_98 == 0) {
        return 0;
    }
    return FUN_00146004(&self->unk_114);
}

s32 FUN_001cdc6c(u32* p, void* arg); // 0x1CDC6C

s32 FUN_001c677c(Unk180404* self, void* arg) {
    if (self->unk_98 == 0) {
        return 0;
    }
    return FUN_001cdc6c(&self->unk_114, arg);
}
}
