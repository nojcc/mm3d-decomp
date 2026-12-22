/* armcc 5.04 b82 matched TU. */
/* FUN_004390a0 (0x4390A0): hands its position to FUN_00486fdc with its parameters once the picture box is out and one
 * of two events is set. Written from the game's code. */
#include "global.h"

typedef struct Unk4390A0 {
    /* 0x0 */ Actor actor;
} Unk4390A0;

extern "C" {

void FUN_004390a0(Actor* thisx, PlayState* play) {
    Unk4390A0* self = (Unk4390A0*)thisx;

    if (FUN_0017697c() && ((gCommonData.save.eventInf[4] & 2) || (gCommonData.save.eventInf[3] & 0x20))) {
        FUN_00486fdc((s32)&self->actor.world.pos, thisx->params | 0x1000000);
    }
}
}
