/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Akindonuts/z_en_akindonuts.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and for the animation
 * change, which in MM3D goes through FUN_00315444 rather than SubS_ChangeAnimationByInfoS;
 * MM3D sets the velocity before unk_34C and tests the height the other way round. In func_80BEEB20 MM3D tests the
 * end of the animation with FUN_0022dc60(skel, endFrame, 2/3), endFrame being FUN_00240c08's s32 (mm keeps the
 * current frame in an s16 and compares), sets shape.shadowDraw to ActorShadow_DrawCircle after the changes to
 * animations 3 and 2 and to NULL after the change to 17, waits Rand_ZeroOne() * 10 frames scaled to 30 a second
 * (* 3 / 2, rounded) and FUN_001f7488(40, 40) where mm's is Rand_S16Offset(40, 40). */
#include "game/actors/En_Akindonuts/z_en_akindonuts.h"

extern "C" {

void func_80BEF9F0(EnAkindonuts* self, PlayState* play) {
    self->unk_352 += self->unk_362;
    if (self->unk_34C >= 1.0f) {
        self->actor.velocity.y = 5.0f;
        self->unk_34C = 1.0f;
    } else {
        self->actor.velocity.y = 5.0f;
        self->unk_34C += 0.1f;
    }

    if (self->actor.world.pos.y > (self->actor.home.pos.y + 200.0f)) {
        Math_ApproachF(&self->actor.velocity.y, 0.0f, 0.2f, 1.0f);
        self->animIndex = ENAKINDONUTS_ANIM_10;
        FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, self->animIndex);
        if (ENAKINDONUTS_GET_3(&self->actor) == ENAKINDONUTS_3_2) {
            self->unk_32C |= 0x2;
        }
        self->unk_356 = 0;
        self->actionFunc = func_80BEFAF0;
    }
}

void func_80BEEB20(EnAkindonuts* self, PlayState* play) {
    s32 endFrame = FUN_00240c08(&self->skelAnime, sEnAkindonutsAnimationInfo[self->animIndex].animation);
    s16 phi_v0;

    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0xE38);

    if ((self->actor.playerHeightRel < 50.0f) && (self->actor.playerHeightRel > -50.0f)) {
        phi_v0 = true;
    } else {
        phi_v0 = false;
    }

    if (phi_v0) {
        if (self->actor.xzDistToPlayer < 200.0f) {
            phi_v0 = true;
        } else {
            phi_v0 = false;
        }

        if (phi_v0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_AKINDONUTS_HIDE);
            self->actionFunc = func_80BEEDC0;
            self->animIndex = ENAKINDONUTS_ANIM_3;
            self->collider.dim.height = 64;
            FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_3);
            self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
            return;
        }
    }

    if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
        if ((self->animIndex == ENAKINDONUTS_ANIM_4) || (self->animIndex == ENAKINDONUTS_ANIM_18)) {
            self->animIndex = ENAKINDONUTS_ANIM_17;
            self->collider.dim.height = 0;
            Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_DOWN);
            FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_17);
            self->actor.shape.shadowDraw = NULL;
        } else if (self->animIndex == ENAKINDONUTS_ANIM_2) {
            self->animIndex = ENAKINDONUTS_ANIM_16;
            self->collider.dim.height = 32;
            Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_UP);
            FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_16);
        } else if (self->animIndex == ENAKINDONUTS_ANIM_17) {
            phi_v0 = DECR(self->unk_33A);
            if (phi_v0 == 0) {
                self->unk_33A = Rand_ZeroOne() * 10.0f * 3.0f / 2.0f + 0.5f;
                self->animIndex = ENAKINDONUTS_ANIM_2;
                self->collider.dim.height = 32;
                FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_2);
                self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
            }
        } else if (self->animIndex == ENAKINDONUTS_ANIM_16) {
            phi_v0 = DECR(self->unk_33A);
            if (phi_v0 == 0) {
                self->unk_33A = FUN_001f7488(40, 40);
                self->animIndex = ENAKINDONUTS_ANIM_18;
                self->collider.dim.height = 32;
                FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_18);
            }
        }
    }
}
}
