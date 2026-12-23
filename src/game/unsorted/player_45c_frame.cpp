/* armcc 5.04 b82 matched TU. */
/* FUN_0017ffac (0x17FFAC): sets the frame of the player at +0x45C. Written from the game's code. */
#include "grezzo/class_0063ab30.h"

struct Unk17FFAC : Unk63AB30 {
    /* 0x16C */ char unk_16C[0x2F0];
    /* 0x45C */ Unk63AB30Part* player;
};

extern "C" {

void FUN_0017ffac(Unk17FFAC* self, s32 frame) {
    UiAnimPlayer_SetFrame(self->player, frame);
    FUN_0017ffd4(self->player, self);
}
}
