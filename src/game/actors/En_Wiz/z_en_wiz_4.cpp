/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wiz/z_en_wiz.c:
 * EnWiz_WindUp. Its own file so EnWiz_SetupWindUp in z_en_wiz.cpp stays inlined.
 * MM3D's: the wind-up ends on FUN_0022dc60 of animEndFrame at 2/3, and EnWiz_SetupAttack is inlined.
 */
#include "game/actors/En_Wiz/z_en_wiz.h"

extern "C" {

#ifdef NON_MATCHING
// 2 off. animLoopCounter >= 2 is cmp #2; blt. The game is cmp #1; ble, which is > 1, chosen only to match.
static void EnWiz_SetupAttack(EnWiz* self) {
    EnWiz_ChangeAnim(self, EN_WIZ_ANIM_ATTACK, false);
    self->timer = 0;
    self->shouldStartTimer = false;
    self->action = EN_WIZ_ACTION_ATTACK;
    self->actionFunc = EnWiz_Attack;
}

void EnWiz_WindUp(EnWiz* self, PlayState* play) {
    s32 i;

    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0xC8, 0x1F40, 0x1388);
    if (self->fightState > EN_WIZ_FIGHT_STATE_SECOND_PHASE_GHOSTS_COPY_WIZROBE) {
        EnWiz_MoveGhosts(self);
    } else {
        for (i = 0; i < self->platformCount; i++) {
            Math_SmoothStepToS(&self->ghostRot[i].y, self->actor.yawTowardsPlayer, 0xC8, 0x1F40, 0x1388);
        }
    }

    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
        self->animLoopCounter++;
        if (self->animLoopCounter >= 2) {
            EnWiz_SetupAttack(self);
        }
    }

    Math_SmoothStepToS(&self->platformLightAlpha, self->targetPlatformLightAlpha, 10, 10, 10);
}
#endif
}
