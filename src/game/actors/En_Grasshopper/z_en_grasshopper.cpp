/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Grasshopper/z_en_grasshopper.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame count:
 * EnGrasshopper_Bank waits 150 frames after banking (mm's 100), and EnGrasshopper_Dead's ice
 * lasts under 3 frames (mm's 2), over 8 body parts (mm's 12), and it waits for the end frame with MM3D's
 * Animation_OnFrame, FUN_0022dc60. EnGrasshopper_SetupFall is static because MM3D inlines it, and sets the action
 * after the speeds. */
#include "game/actors/En_Grasshopper/z_en_grasshopper.h"

extern "C" {

#ifdef NON_MATCHING
// 6 words off: 0xBB8 and &targetBankRot are kept in r9 and r8 the other way round. MM3D sets the action and timers
// before the decision.
void EnGrasshopper_Bank(EnGrasshopper* self, PlayState* play) {
    Actor_PlaySfx(&self->actor, NA_SE_EN_BATTA_FLY);
    switch (self->bankState) {
        case DRAGONFLY_BANK_STATE_BANKING:
            Math_SmoothStepToS(&self->actor.world.rot.y, self->targetBankRot.y, 0x64, 0x3E8, 0x3E8);
            Math_SmoothStepToS(&self->actor.world.rot.z, 0x4000, 0x64, 0x1F40, 0xBB8);
            if (fabsf(self->actor.world.rot.y - (f32)self->targetBankRot.y) < 10.0f) {
                self->postBankTimer = 150;
                self->bankState = DRAGONFLY_BANK_STATE_DONE;
            }
            break;

        case DRAGONFLY_BANK_STATE_DONE:
            Math_SmoothStepToS(&self->actor.world.rot.z, 0, 0x64, 0x1F40, 0xBB8);
            if (self->postBankTimer == 0) {
                self->action = DRAGONFLY_ACTION_ROAM_IN_CIRCLES;
                self->timer = 0;
                self->waitTimer = self->timer;
                self->decision = DRAGONFLY_DECISION_ATTACK;
                self->actionFunc = EnGrasshopper_RoamInCircles;
            }
            break;

        default:
            break;
    }
}
#endif

static void EnGrasshopper_SetupFall(EnGrasshopper* self) {
    EnGrasshopper_ChangeAnim(self, DRAGONFLY_ANIM_FALL);
    self->actor.speed = 0.0f;
    self->approachSpeed = 0.0f;
    self->action = DRAGONFLY_ACTION_FALL;
    self->actionFunc = EnGrasshopper_Fall;
}

void EnGrasshopper_Dead(EnGrasshopper* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.world.rot.z, 0, 5, 0x3E8, 5);
    if (((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
         (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) &&
        (self->drawDmgEffTimer < 3)) {
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, DRAGONFLY_BODYPART_MAX, 2, 0.3f, 0.2f);
        self->drawDmgEffTimer = 0;
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
    }

    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        EnGrasshopper_SetupFall(self);
    }
}
}
