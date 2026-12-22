/* armcc 5.04 b82 matched TU. */
/* FUN_0041a374 (0x41A374): has the wolfos run at the player with its howl. Written from the game's code. */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

void FUN_0041a374(Actor* thisx) {
    EnWf* self = (EnWf*)thisx;
    thisx->child = NULL;
    thisx->shape.rot.y = thisx->yawTowardsPlayer;
    Actor_PlaySfx(thisx, 0x10004A4);
    self->collider2.base.acFlags |= 1;
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)1, -4.0f);
    thisx->world.rot.y = thisx->shape.rot.y;
    thisx->speed = 8.0f;
    self->actionFunc = func_8099149C;
}
}
