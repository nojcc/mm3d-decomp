/* armcc 5.04 b82 matched TU. */
/* FUN_00145880 (0x145880): starts the player at +0x530 and keeps its argument; returns whether it failed. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk145880 {
    /* 0x000 */ char unk_000[0x530];
    /* 0x530 */ char unk_530[0x1B4];
    /* 0x6E4 */ f32 unk_6E4;
    /* 0x6E8 */ s32 unk_6E8;
    /* 0x6EC */ bool unk_6EC;
} Unk145880;

extern "C" {

s32 FUN_00145880(Unk145880* self, void** handle, s32 arg2) {
    s32 ret = FUN_0017bf64(self->unk_530, handle, arg2, 0);

    self->unk_6E8 = arg2;
    self->unk_6E4 = 1.0f;
    self->unk_6EC = false;
    return (u8)ret == 0;
}
}
