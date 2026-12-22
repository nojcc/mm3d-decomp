/* armcc 5.04 b82 matched TU. */
/* FUN_004d63b4 (0x4D63B4): shows itself and its collision, or hides them, by its parameters and what FUN_004de2d8
 * returns. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004d63b4(Actor* thisx, PlayState* play) {
    DynaPolyActor* self = (DynaPolyActor*)thisx;
    s32 index = (self->actor.params & 3) * 2;

    if (FUN_004de2d8((struct Unk4DE2D8*)((char*)play + 0xAB0), 1)) {
        index++;
    }
    if ((1 << index) & 0xA5) {
        thisx->draw = NULL;
        FUN_004d66a0(play, &play->colCtx.dyna, self->bgId);
    } else {
        thisx->draw = FUN_004d6380;
        FUN_004e9810(play, &play->colCtx.dyna, self->bgId);
    }
}
}
