/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Thiefbird/z_en_thiefbird.c.
 * func_80C1215C, with func_80C114C0, func_80C1242C, func_80C12744 and func_80C11538 (EnThiefbird_SetupFly here)
 * inlined. `this` is `self`. */
#include "game/actors/En_Thiefbird/z_en_thiefbird.h"

#define TAKKURI_ANIM_FLY_WITH_ITEM ((struct AnimationHeader*)1) // mm's gTakkuriFlyWithItemAnim
#define TAKKURI_ANIM_FLY ((struct AnimationHeader*)2)           // mm's gTakkuriFlyAnim
#define ACTOR_FLAG_HOOKSHOT_PULLS_ACTOR (1 << 9)

extern "C" {

static void func_80C114C0(EnThiefbird* self, PlayState* play) {
    if (self->drawDmgEffType == 10) {
        self->drawDmgEffType = 0;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_THIEFBIRD_BODYPART_MAX, 2, 0.2f, 0.2f);
        self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_ACTOR;
    }
}

static void func_80C1242C(EnThiefbird* self) {
    FUN_0046bf8c(&self->skelAnime, TAKKURI_ANIM_FLY_WITH_ITEM, 2.0f, 0.0f, 0.0f, ANIMMODE_LOOP, -4.0f);
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->collider.base.acFlags |= AC_ON;
    self->actionFunc = func_80C124B0;
    self->actor.speed = 8.0f;
}

static void func_80C12744(EnThiefbird* self) {
    Animation_MorphToLoop(&self->skelAnime, TAKKURI_ANIM_FLY, -4.0f);
    FUN_0046bf8c(&self->skelAnime, TAKKURI_ANIM_FLY, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP_INTERP, -4.0f);
    self->actor.speed = 4.0f * 2.0f / 3;
    self->unk_190 = 0;
    self->collider.base.acFlags |= AC_ON;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    FUN_004f7144(&self->skelAnime, 3.0f);
    self->actionFunc = func_80C127F4;
}

static void EnThiefbird_SetupFly(EnThiefbird* self) {
    Animation_MorphToLoop(&self->skelAnime, TAKKURI_ANIM_FLY, -4.0f);
    self->unk_18E = 90;
    self->collider.base.acFlags |= AC_ON;
    self->actionFunc = func_80C11590;
}

void func_80C1215C(EnThiefbird* self, PlayState* play) {
    if (self->unk_18E != 0) {
        self->unk_18E--;
    }

    if (self->drawDmgEffType == 10) {
        if (self->unk_18E > 55) {
            return;
        }
        func_80C114C0(self, play);
        self->actor.speed = 4.0f * 2.0f / 3;
    }

    SkelAnime_Update(&self->skelAnime);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->unk_192 = self->actor.wallYaw;
    } else if (self->unk_904 == 0) {
        self->unk_192 = BINANG_ROT180(self->actor.yawTowardsPlayer);
    } else {
        self->unk_192 = FUN_004e81c4(&self->actor, &D_80C13920);
        self->unk_190 = FUN_004e81bc(&self->actor, &D_80C13920);
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->unk_192, 6, 0x1000, 0x100);
    Math_SmoothStepToS(&self->actor.shape.rot.x, self->unk_190, 5, 0x100, 0x10);
    if (self->unk_18E == 0) {
        if (self->unk_904 != 0) {
            func_80C1242C(self);
        } else if (self->unk_3EC != 0) {
            func_80C12744(self);
        } else {
            EnThiefbird_SetupFly(self);
        }
    }
}
}
