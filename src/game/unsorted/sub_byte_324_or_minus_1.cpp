/* armcc 5.04 b82 matched TU. */
/* FUN_001272a8 (0x1272A8): the signed byte at +0x324 of the object at +0 when the byte at +4 is set, else -1. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk1272A8Obj {
    /* 0x0 */ char unk_0[0x324];
    /* 0x324 */ s8 unk_324;
} Unk1272A8Obj;

typedef struct Unk1272A8 {
    /* 0x0 */ Unk1272A8Obj* unk_0;
    /* 0x4 */ u8 unk_4;
} Unk1272A8;

extern "C" {

s32 FUN_001272a8(Unk1272A8* self) {
    if (!self->unk_4) {
        return -1;
    }
    return self->unk_0->unk_324;
}
}
