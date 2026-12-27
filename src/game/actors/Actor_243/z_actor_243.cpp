/* armcc 5.04 b82. FUN_004d63b4 is NON_MATCHING: see the comment on it. */
/* Actor 0x243's update (0x4D63B4): shows itself and its collision, or hides them, by its parameters and what
 * FUN_004de2d8 returns. Written from the game's code. */
#include "game/actors/Actor_243/z_actor_243.h"

extern "C" {

#ifdef NON_MATCHING
// 6 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void FUN_004d63b4(Actor* thisx, PlayState* play) {
    Unk4D63B4* self = (Unk4D63B4*)thisx;
    s32 index = (self->dyna.actor.params & 3) * 2;

    if (FUN_004de2d8(&play->colCtx, 1)) {
        index++;
    }
    if ((1 << index) & 0xA5) {
        self->dyna.actor.draw = NULL;
        FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
    } else {
        self->dyna.actor.draw = FUN_004d6380;
        FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
    }
}
#endif
}
