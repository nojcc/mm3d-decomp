/* armcc 5.04 b82 matched TU. */
/* FUN_00376d88 (0x376D88): blocks the player's attack: raises its guard for 30 frames. Written from the game's code. */
#include "game/actors/En_Ik/z_en_ik.h"

extern "C" {

static inline void EnIk_SetupBlock(EnIk* self) {
    self->actor.speed = 0.0f;
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)6, 2.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)6), 2, -2.0f);
    self->timer = 30;
    self->actionFunc = EnIk_Block;
}

s32 FUN_00376d88(EnIk* self, PlayState* play) {
    if (self->unk_E7C != 0 && self->actionFunc != EnIk_Block &&
        func_800BE184(play, &self->actor, 100.0f, 0x2710, 0x4000, self->actor.shape.rot.y)) {
        EnIk_SetupBlock(self);
        return true;
    }
    return false;
}
}
