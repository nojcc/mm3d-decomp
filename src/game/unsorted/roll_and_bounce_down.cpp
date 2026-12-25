/* armcc 5.04 b82. */
/* FUN_00457558 (0x457558): sinks, bouncing a few times, and is removed far below. Written from the game's code. */
#include "global.h"

typedef struct Unk457558 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x11F0];
    /* 0x13E8 */ s16 unk_13E8;
    /* 0x13EA */ s16 unk_13EA;
    /* 0x13EC */ s16 bounces;
    /* 0x13EE */ char unk_13EE[0x12];
    /* 0x1400 */ f32 unk_1400;
} Unk457558;

extern "C" {

#ifdef NON_MATCHING
// 9 words off: the game computes the player's address in r1 with play kept in r0; this keeps play in r3.
void FUN_00457558(Actor* thisx, PlayState* play) {
    Unk457558* self = (Unk457558*)thisx;

    if ((GET_PLAYER(play)->stateFlags3 & 0x10000000) || self->unk_1400 - 1000.0f > thisx->world.pos.y) {
        Actor_Kill(thisx);
        return;
    }
    thisx->world.pos.y -= 2.0f / 3.0f;
    Actor_UpdateBgCheckInfo(play, thisx, 10.0f, 10.0f, 10.0f, 4);
    if (thisx->bgCheckFlags & 1) {
        self->unk_13EA = (self->unk_13EA >> 3) * 7;
        if (self->bounces > 0) {
            self->bounces--;
        } else {
            Actor_Kill(thisx);
            return;
        }
    }
    self->unk_13E8 += self->unk_13EA;
    self->unk_13EA -= self->unk_13E8 >> 6;
}
#endif
}
