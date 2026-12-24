/* armcc 5.04 b82 matched TU. */
/* Actor 0x243's update (0x4D63B4): shows itself and its collision, or hides them, by its parameters and what
 * FUN_004de2d8 returns. Written from the game's code. */
#include "game/actors/Actor_243/z_actor_243.h"

extern "C" {

void FUN_004d63b4(Actor* thisx, PlayState* play) {
    Unk4D63B4* self = (Unk4D63B4*)thisx;
    s32 index = (self->dyna.actor.params & 3) * 2;

    if (FUN_004de2d8(&play->colCtx, 1)) {
        index++;
    }
    if ((1 << index) & 0xA5) {
        thisx->draw = NULL;
        FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
    } else {
        thisx->draw = FUN_004d6380;
        FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
    }
}
}
