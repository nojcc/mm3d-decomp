/* armcc 5.04 b82 matched TU. */
/* FUN_0027ed28 (0x27ED28): spawns the ice at the animation's cue, and turns the actor to face forward. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk27ED28 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ SkelAnime skel;
    /* 0x28C */ char unk_28C[0x793];
    /* 0xA1F */ u8 unk_A1F;
    /* 0xA20 */ char unk_A20[0x5];
    /* 0xA25 */ u8 unk_A25;
} Unk27ED28;

extern "C" {

void FUN_0027ed28(Unk27ED28* self, PlayState* play) {
    self->unk_A25 = 60;
    if (FUN_004cfac0(&self->skel, self->skel.unk_3C.endFrame, 2.0f / 3.0f)) {
        self->unk_A1F = 5;
        FUN_00309e28(self, play, 1, 1);
    }
    Math_ApproachS(&self->actor.shape.rot.z, 0, 10, 0x900);
}
}
