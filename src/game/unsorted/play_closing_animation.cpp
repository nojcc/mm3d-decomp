/* armcc 5.04 b82 matched TU. */
/* FUN_005aa6e4 (0x5AA6E4): plays its closing animation unless it already plays, and clears its choice. Written from the
 * game's code. */
#include "global.h"
#include "z3Dlayout.h"

struct Unk5AA6E4 {
    /* 0x00 */ char unk_00[0x4C];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ char unk_50[8];
    /* 0x58 */ UiAnimPlayer* player;
    /* 0x5C */ char unk_5C[4];
    /* 0x60 */ UiAnim* anim;
}; // size = 0x64

extern "C" {

void FUN_005aa6e4(Unk5AA6E4* self) {
    if (self->unk_4C != 0xFF) {
        if (self->player->anim != self->anim) {
            UiAnimPlayer_Play(self->player, self->anim, 0, 0.0f);
        }
        self->unk_4C = 0xFF;
    }
}
}
