/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * EnKaizoku_SetupDefeatKnockdown. `this` is `self`. mm's PictoActor is the actor. The yaw rotation is
 * FUN_00226120 and Matrix_MultVecZ is inlined. The defeat animation is index 16. */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

// mm's Matrix_MultVecZ, on a matrix of the caller's.
static inline void Matrix_MultVecZ(MtxF* mtx, f32 z, Vec3f* dest) {
    dest->x = mtx->mf[0][3] + mtx->mf[0][2] * z;
    dest->y = mtx->mf[1][3] + mtx->mf[1][2] * z;
    dest->z = mtx->mf[2][3] + mtx->mf[2][2] * z;
}

void EnKaizoku_SetupDefeatKnockdown(EnKaizoku* self, PlayState* play) {
    Vec3f knockback;
    MtxF mtx;

    self->actor.flags |= ACTOR_FLAG_FREEZE_EXCEPTION;
    FUN_00226120(&mtx, MTXMODE_NEW, BINANG_TO_RAD(self->actor.yawTowardsPlayer));
    Matrix_MultVecZ(&mtx, -10.0f, &knockback);
    Math_Vec3f_Copy(&self->velocity, &knockback);
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_DEFEAT);

    if (((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
         (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) &&
        (self->drawDmgEffTimer == 0)) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
    }
    self->actor.speed = 0.0f;
    self->animationsDisabled = true;
    Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_123);
    Enemy_StartFinishingBlow(play, &self->actor);
    Actor_PlaySfx(&self->actor, NA_SE_EN_PIRATE_DEAD);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.flags &= ~ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    self->cutsceneTimer = 0;
    self->cutsceneState = 0;
    self->action = KAIZOKU_ACTION_KNOCK_DOWN;
    self->actionFunc = EnKaizoku_DefeatKnockdown;
}
}
