/* armcc 5.04 b82 matched TU. */
/* FUN_0059e024 (0x59E024): runs FUN_00593128 on +4 and +0x30 and clears its first byte; returns itself. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk59E024 {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ char unk_1[0x3];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ char unk_8[0x28];
    /* 0x30 */ u32 unk_30;
} Unk59E024;

extern "C" {

void FUN_00593128(void* p); // 0x593128

Unk59E024* FUN_0059e024(Unk59E024* self) {
    FUN_00593128(&self->unk_4);
    FUN_00593128(&self->unk_30);
    self->unk_0 = 0;
    return self;
}
}
