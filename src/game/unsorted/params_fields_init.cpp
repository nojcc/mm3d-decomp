/* armcc 5.04 b82 matched TU. */
/* FUN_003b37b8 (0x3B37B8): reads its four parameter fields, goes away unless they are in range, and starts with
 * FUN_002d296c. Written from the game's code. */
#include "global.h"

typedef struct Unk3B37B8 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ void* actionFunc;
    /* 0x1FC */ s16 unk_1FC;
    /* 0x1FE */ s16 unk_1FE;
    /* 0x200 */ s16 unk_200;
    /* 0x202 */ s16 unk_202;
} Unk3B37B8;

extern "C" {

void FUN_003b37b8(Actor* thisx, PlayState* play) {
    Unk3B37B8* self = (Unk3B37B8*)thisx;
    self->unk_1FC = (thisx->params & 0xF000) >> 12;
    self->unk_1FE = (thisx->params & 0x700) >> 8;
    self->unk_200 = (thisx->params & 0x60) >> 5;
    self->unk_202 = thisx->params & 0x1F;
    if (self->unk_1FE >= 4 || self->unk_202 >= 5 || (self->unk_202 != 2 && self->unk_202 != 3 && self->unk_202 != 4)) {
        Actor_Kill(thisx);
        return;
    }
    Actor_ProcessInitChain(thisx, D_0068B830);
    self->actionFunc = (void*)FUN_002d296c;
}
}
