/* armcc 5.04 b82 matched TU. */
/* FUN_004da8cc (0x4DA8CC): sets its action to FUN_0024c368, and removes the actor when the play state's unk_883B is
 * set. Written from the game's code. */
#include "global.h"

typedef struct Unk4DA8CC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ void (*actionFunc)(struct Unk4DA8CC* self, PlayState* play);
} Unk4DA8CC;

extern "C" {

void FUN_004da8cc(Actor* thisx, PlayState* play) {
    Unk4DA8CC* self = (Unk4DA8CC*)thisx;

    if (play->unk_883B != 0) {
        Actor_Kill(thisx);
    }
    self->actionFunc = FUN_0024c368;
}
}
