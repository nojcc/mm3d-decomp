/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hg/z_en_hg.c.
 * EnHg_ChasePlayer, in its own unit so the static in z_en_hg.cpp stays inlined.
 * MM3D's edits: speed is 1.6f * 2/3, the four curFrame bounds are the N64 frames * 2/3, and
 * EnHg_SetupChasePlayerWait's animation change is FUN_0043f6ec (the actor is passed first). */
#include "game/actors/En_Hg/z_en_hg.h"

extern "C" {

#ifdef NON_MATCHING
// 19 off, one word short (67 vs 68). The curFrame range tests are a biased subtract and one compare;
// the game compares the float bits with cmpgt against each bound.
void EnHg_ChasePlayer(EnHg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->actor.speed = 1.6f * 2.0f / 3.0f;
    if (!(player->stateFlags2 & PLAYER_STATE2_USING_OCARINA) && (Message_GetState(&play->msgCtx) == TEXT_STATE_NONE)) {
        if (((self->skelAnime.unk_3C.curFrame > 9.0f * 2.0f / 3.0f) &&
             (self->skelAnime.unk_3C.curFrame < 16.0f * 2.0f / 3.0f)) ||
            ((self->skelAnime.unk_3C.curFrame > 44.0f * 2.0f / 3.0f) &&
             (self->skelAnime.unk_3C.curFrame < 51.0f * 2.0f / 3.0f))) {
            Actor_MoveWithGravity(&self->actor);
            Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x3E8, 0x14);
            self->actor.world.rot.y = self->actor.shape.rot.y;
        }
        if ((Math_Vec3f_DistXZ(&self->actor.world.pos, &self->actor.home.pos) > 200.0f) &&
            (Math_Vec3f_DistXZ(&player->actor.world.pos, &self->actor.home.pos) > 200.0f)) {
            FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_IDLE);
            self->actionFunc = EnHg_ChasePlayerWait;
        }
    }
}
#endif
}
