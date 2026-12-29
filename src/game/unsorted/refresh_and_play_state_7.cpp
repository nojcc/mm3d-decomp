/* armcc 5.04 b82 matched TU. */
/* FUN_0013440c (0x13440C): calls FUN_00143ef4, plays the animation at +0x3B8 and goes to state 7. The code at 0x11D8BC
 * calls it on its object at +0x14C. Written from the game's code. */
#include "global.h"

struct Unk13440C {
    /* 0x000 */ char unk_000[0x178];
    /* 0x178 */ u8 state;
    /* 0x179 */ u8 unk_179;
    /* 0x17A */ char unk_17A[0x226];
    /* 0x3A0 */ UiAnimPlayer* player;
    /* 0x3A4 */ char unk_3A4[0x14];
    /* 0x3B8 */ UiAnim* anim;
};

extern "C" {

void FUN_0013440c(Unk13440C* self) {
    self->unk_179 = 0;
    FUN_00143ef4(self);
    UiAnimPlayer_Play(self->player, self->anim, 0, 0.0f);
    self->state = 7;
}
}
