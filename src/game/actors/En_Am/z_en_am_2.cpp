/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Am/z_en_am.c: func_808B0358, which MM3D
 * calls out of line from func_808B066C (z_en_am.cpp), and func_808B07A8, which inlines it and func_808B0820. Bodies as
 * mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's hop: speed 4 where mm's is 6,
 * explodeTimer 5 and 96 where mm's are 3 and 64, and the animation as an index (FUN_0051719c). MM3D sets the actor's
 * speed first.
 * func_808AFF9C, which MM3D calls out of line from func_808B0508 (z_en_am.cpp), plays the pushed-back animation
 * (an index, with Animation_GetLastFrame as FUN_00240c08 and Animation_Change as FUN_0046bf8c) on MM3D's second
 * skeleton too, right after the first.
 * EnAm_ApplyEnemyTexture and func_808B0B4C inline func_808B0358 too. EnAm_ApplyEnemyTexture steps textureBlend by 13
 * (20 in mm), computing the new value once before the check; when done it sets shape.yOffset first and sets the enemy
 * collider's dmgFlags to 0xF7CFFFFF (0x81C2C788 in mm); while shaking it stores textureBlend before the position.
 */
#include "game/actors/En_Am/z_en_am.h"

extern "C" {

void func_808B0358(EnAm* self) {
    FUN_0051719c(&self->skelAnime, ARMOS_ANIM_HOP, 4.0f);
    self->actor.speed = 0.0f;
    self->explodeTimer = 5;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->speed = 4.0f;
    self->actionFunc = func_808B03C0;
}

static void func_808B0820(EnAm* self) {
    FUN_0051719c(&self->skelAnime, ARMOS_ANIM_HOP, 4.0f);
    self->actor.speed = 0.0f;
    self->explodeTimer = 96;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->speed = 4.0f;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->actionFunc = func_808B0894;
}

void func_808B07A8(EnAm* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    if (SkelAnime_Update(&self->skelAnime)) {
        if (self->actor.colChkInfo.health == 0) {
            func_808B0820(self);
        } else {
            self->enemyCollider.base.acFlags |= AC_ON;
            func_808B0358(self);
        }
    }
}

void func_808AFF9C(EnAm* self) {
    f32 endFrame = FUN_00240c08(&self->skelAnime, ARMOS_ANIM_PUSHED_BACK);

    FUN_0046bf8c(&self->skelAnime, ARMOS_ANIM_PUSHED_BACK, 0.0f, endFrame, endFrame, ANIMMODE_LOOP, 0.0f);
    FUN_0046bf8c(&self->skelAnime2, ARMOS_ANIM_PUSHED_BACK, 0.0f, endFrame, endFrame, ANIMMODE_LOOP, 0.0f);
    self->enemyCollider.elem.acDmgInfo.dmgFlags = 0x80000088;
    self->interactCollider.elem.acDmgInfo.dmgFlags = 0x77CFFF77;
    if (self->actor.colChkInfo.health != 0) {
        self->enemyCollider.base.atFlags &= ~AT_ON;
    }
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    self->actionFunc = EnAm_RemoveEnemyTexture;
}

void EnAm_ApplyEnemyTexture(EnAm* self, PlayState* play) {
    s32 tempTextureBlend = self->textureBlend + 13;
    f32 cos;
    u8 pad;
    f32 rand;
    f32 sin;

    if (tempTextureBlend >= 255) {
        self->actor.shape.yOffset = 0.0f;
        self->textureBlend = 255;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->enemyCollider.elem.acDmgInfo.dmgFlags = 0xF7CFFFFF;
        self->interactCollider.elem.acDmgInfo.dmgFlags = 0x760D3877;
        self->enemyCollider.base.atFlags |= AT_ON;
        func_808B0358(self);
    } else {
        rand = Rand_CenteredFloat(10.0f);
        cos = Math_CosS(self->actor.shape.rot.y) * rand;
        sin = Math_SinS(self->actor.shape.rot.y) * rand;
        self->textureBlend = tempTextureBlend;
        self->actor.world.pos.x = self->actor.home.pos.x + cos;
        self->actor.world.pos.z = self->actor.home.pos.z + sin;
    }
}

void func_808B0B4C(EnAm* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    if (SkelAnime_Update(&self->skelAnime)) {
        func_808B0358(self);
    }
}
}
