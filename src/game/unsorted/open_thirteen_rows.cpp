/* armcc 5.04 b82 matched TU. */
/* FUN_00133a34 (0x133A34): sets up a screen of thirteen rows (FUN_00143790) and plays one of its two animations by
 * the mode. The code at 0x11D8BC calls it on its object at +0x148. Written from the game's code. */
#include "global.h"

struct Unk133A34 {
    /* 0x000 */ char unk_000[0x174];
    /* 0x174 */ void* unk_174; // the 0x11D8BC object's +0x170
    /* 0x178 */ u8 state;
    /* 0x179 */ u8 unk_179;
    /* 0x17A */ char unk_17A[0x2A2];
    /* 0x41C */ UiAnimPlayer* player;
    /* 0x420 */ UiAnim* anim0;
    /* 0x424 */ char unk_424[0x8];
    /* 0x42C */ UiAnim* anim1;
    /* 0x430 */ char unk_430[0x8];
    /* 0x438 */ u8 unk_438;
};

extern "C" {

void FUN_00133a34(Unk133A34* self, s32 mode, u8 arg2, void* arg3) {
    s32 i;

    self->unk_174 = arg3;
    self->unk_179 = 0;
    u8 number = 0;
    if (arg2 != 0) {
        number = arg2 + 1;
    }
    self->unk_438 = number;
    for (i = 0; i < 13; i++) {
        FUN_00143790(self, i);
    }
    if (mode == 0) {
        UiAnimPlayer_Play(self->player, self->anim0, 0, 0.0f);
        self->state = 1;
    } else if (mode == 1) {
        UiAnimPlayer_Play(self->player, self->anim1, 0, 0.0f);
        self->state = 5;
    }
}
}
