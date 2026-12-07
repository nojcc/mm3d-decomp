/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wiz/z_en_wiz.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Wiz/z_en_wiz.h"

extern "C" {

void EnWiz_Disappear(EnWiz* self, PlayState* play) {
    s32 i;

    Math_SmoothStepToS(&self->angularVelocity, 0, 0xA, 0xBB8, 0x14);
    self->actor.world.rot.y += self->angularVelocity;
    if ((self->fightState == EN_WIZ_FIGHT_STATE_FIRST_PHASE) || (self->action == EN_WIZ_ACTION_DAMAGED)) {
        Math_ApproachZeroF(&self->scale, 0.3f, 0.01f);
        Math_SmoothStepToS(&self->platformLightAlpha, self->targetPlatformLightAlpha, 5, 50, 0);
    } else {
        Math_ApproachZeroF(&self->scale, 0.3f, 0.001f);
        Math_SmoothStepToS(&self->platformLightAlpha, self->targetPlatformLightAlpha, 10, 50, 0);
        for (i = 0; i < self->platformCount; i++) {
            self->ghostRot[i].y += self->angularVelocity;
        }
    }

    Math_Vec3f_Copy(&self->staffTargetFlameScale, &gZeroVec3f);
    if (self->scale < 0.001f) {
        self->scale = 0.0f;

        if ((self->introCutsceneState == EN_WIZ_INTRO_CS_DISAPPEAR) && (self->introCutsceneTimer == 0)) {
            self->introCutsceneState = EN_WIZ_INTRO_CS_END;
            CutsceneManager_Stop(self->actor.csId);
            self->actor.flags &= ~ACTOR_FLAG_FREEZE_EXCEPTION;
        }

        if (self->introCutsceneState != EN_WIZ_INTRO_CS_DISAPPEAR) {
            self->alpha = 0;
            if (self->fightState == EN_WIZ_FIGHT_STATE_FIRST_PHASE) {
                self->ghostColliders.elements[0].base.acDmgInfo.dmgFlags = 0x1000202;
            }

            self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
            self->actionFunc = EnWiz_SetupAppear;
        }
    }
}
}
