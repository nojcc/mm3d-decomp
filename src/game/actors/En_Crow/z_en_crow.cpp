/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Crow/z_en_crow.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnCrow_SetupFlyIdle
 * is static (MM3D inlines it into EnCrow_Respawn), sets timer to 150 (mm's 100), and sets playSpeed second, through
 * FUN_004f7144, which the link replaces with its one store (mm sets it last).
 * EnCrow_PostLimbDraw (0x375144) takes the limb's matrix where mm takes dList and rot, so Matrix_MultVecX and
 * Matrix_MultZero work on it. The crow's skeleton has 8 limbs (0x3541D8), mm's without the NONE limb, and the limb
 * numbers here are read as mm's minus one. Each wing tip has its own case; read that way they are crossed: limb 5 (mm's
 * left wing tip) writes GUAY_BODYPART_RIGHT_WING_TIP and limb 3 (mm's right) GUAY_BODYPART_LEFT_WING_TIP. Whether
 * MM3D's skeleton keeps mm's limb order is not known.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Crow/z_en_crow.h"

extern "C" {

// mm's Matrix_MultVecX and Matrix_MultZero, on the limb's matrix.
static inline void Matrix_MultVecX(MtxF* mtx, f32 x, Vec3f* dest) {
    dest->x = mtx->mf[0][3] + mtx->mf[0][0] * x;
    dest->y = mtx->mf[1][3] + mtx->mf[1][0] * x;
    dest->z = mtx->mf[2][3] + mtx->mf[2][0] * x;
}

static inline void Matrix_MultZero(MtxF* mtx, Vec3f* dest) {
    CopyF32(&dest->x, &mtx->mf[0][3]);
    CopyF32(&dest->y, &mtx->mf[1][3]);
    CopyF32(&dest->z, &mtx->mf[2][3]);
}

static void EnCrow_SetupFlyIdleInline(EnCrow* self) {
    self->timer = 150;
    FUN_004f7144(&self->skelAnime, 1.0f);
    self->collider.base.acFlags |= AC_ON;
    self->actionFunc = EnCrow_FlyIdle;
}

void EnCrow_Respawn(EnCrow* self, PlayState* play) {
    f32 scaleTarget;

    if (self->timer != 0) {
        self->timer--;
    }
    if (self->timer == 0) {
        SkelAnime_Update(&self->skelAnime);
        self->actor.draw = EnCrow_Draw;
        if (self->actor.params != GUAY_TYPE_NORMAL) {
            scaleTarget = 0.03f;
        } else {
            scaleTarget = 0.01f;
        }
        if (Math_StepToF(&self->actor.scale.x, scaleTarget, scaleTarget * 0.1f)) {
            self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            self->actor.colChkInfo.health = 1;
            EnCrow_SetupFlyIdleInline(self);
        }
        CopyF32(&self->actor.scale.y, &self->actor.scale.x);
        CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    }
}

void EnCrow_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnCrow* self = (EnCrow*)thisx;

    switch (limbIndex) {
        case OBJECT_CROW_LIMB_BODY - 1:
            Matrix_MultVecX(mtx, 2500.0f, &self->bodyPartsPos[GUAY_BODYPART_BODY]);
            break;

        case OBJECT_CROW_LIMB_LEFT_WING_TIP - 1:
            Matrix_MultZero(mtx, &self->bodyPartsPos[GUAY_BODYPART_RIGHT_WING_TIP]);
            break;

        case OBJECT_CROW_LIMB_RIGHT_WING_TIP - 1:
            Matrix_MultZero(mtx, &self->bodyPartsPos[GUAY_BODYPART_LEFT_WING_TIP]);
            break;

        case OBJECT_CROW_LIMB_TAIL - 1:
            Matrix_MultZero(mtx, &self->bodyPartsPos[GUAY_BODYPART_TAIL]);
            break;
    }
}
}
