/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_06/z_boss_06.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: sIgosInstance is
 * kept in PlayState, and Boss06_SetupCurtainClosed is static (MM3D inlines it). Boss06_CurtainClosed inlines
 * Boss06_UpdateDamage and Boss06_SetupCurtainBurningCutscene. A null sIgosInstance is treated as the main camera. */
#include "game/actors/Boss_06/z_boss_06.h"
#include "game/actors/En_Knight/z_en_knight.h"

extern "C" {

static void Boss06_SetupCurtainClosed(Boss06* self, PlayState* play) {
    self->actionFunc = Boss06_CurtainClosed;
    self->drawFlags = BOSS06_DRAWFLAG_CURTAIN;
}

void Boss06_CloseCurtain(Boss06* self, PlayState* play) {
    if (play->sIgosInstance->closeCurtainAction != KNIGHT_CLOSE_CURTAIN_ACTION_0) {
        self->maxStepScale = 0.008f;
        Math_ApproachF(&self->lensFlareScale, 0.0f, 0.2f, self->maxStepScale * 30.0f);
        Math_ApproachF(&self->lensFlareYOffset, -70.0f, 0.2f, self->maxStepScale * 70.0f);
        Math_ApproachF(&self->curtainHeight, 0.0f, 0.2f, self->maxStepScale * 110.0f);
        Math_ApproachF(&self->lightRayTopVerticesOffset, -900.0f, 0.2f, self->maxStepScale * 900.0f);
        Math_ApproachF(&self->lightRayBaseOffsetZ, 1350.0f, 0.2f, self->maxStepScale * 1350.0f);
        Math_ApproachF(&self->lightOrbAlphaFactor, 100.0f, 0.2f, self->maxStepScale * 100.0f);

        if (self->lensFlareScale < 5.0f) {
            Math_ApproachF(&self->lightRayBrightness, 0.0f, 1.0f, 0.03f);
        }

        if ((self->lensFlareScale > 0.1f) && ENBOSS06_GET_PARAMS(&self->actor) == 0) {
            // Plays the sfx for just one of the curtains
            Audio_PlaySfx(NA_SE_EV_CURTAIN_DOWN);
        }
    }

    if (play->sIgosInstance->closeCurtainAction == KNIGHT_CLOSE_CURTAIN_ACTION_2) {
        Actor_Kill(self->actor.child);
        self->actor.child = NULL;
        Boss06_SetupCurtainClosed(self, play);
    }
}

static void Boss06_SetupCurtainBurningCutscene(Boss06* self) {
    self->actionFunc = Boss06_CurtainBurningCutscene;
    self->maxStepScale = 0.0f;
    self->lensFlareYOffset = 0.0f;
}

static void Boss06_UpdateDamage(Boss06* self, PlayState* play) {
    if (self->collider.base.acFlags & AC_HIT) {
        self->collider.base.acFlags &= ~AC_HIT;

        if ((self->csState == BOSS06_CS_STATE_BEGIN) &&
            ((play->sIgosInstance == NULL) || (play->sIgosInstance->subCamId == CAM_ID_MAIN))) {
            if (self->actor.colChkInfo.damageEffect == BOSS06_DMGEFF_FIRE_ARROW) {
                Boss06_SetupCurtainBurningCutscene(self);
                Audio_PlaySfx(NA_SE_SY_TRE_BOX_APPEAR);

                self->arrowHitPos.x = -(self->actor.world.pos.x - self->collider.elem.acDmgInfo.hitPos.x);
                self->arrowHitPosScaled.x = self->arrowHitPos.x * 0.35f;

                self->arrowHitPos.y = -((self->actor.world.pos.y + 80.0f) - self->collider.elem.acDmgInfo.hitPos.y);
                self->arrowHitPosScaled.y = self->arrowHitPos.y * -0.35f;
            }
        }
    }
}

void Boss06_CurtainClosed(Boss06* self, PlayState* play) {
    self->lightOrbAlphaFactor = 200.0f;
    self->lightOrbScale = 15.0f;
    Boss06_UpdateDamage(self, play);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    self->collider.dim.pos.z = (self->actor.world.pos.z - 50.0f) + 100.0f;
    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
}
}
