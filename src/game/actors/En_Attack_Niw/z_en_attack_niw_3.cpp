/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Attack_Niw/z_en_attack_niw.c.
 * EnAttackNiw_FlyAway, in its own unit so EnAttackNiw_IsOnScreen stays inlined in z_en_attack_niw.cpp.
 * This file has its own static copy. The X test is written as that file's, the 3DS screen (400 by 240). */
#include "game/actors/En_Attack_Niw/z_en_attack_niw.h"

extern "C" {

static s32 EnAttackNiw_IsOnScreen(EnAttackNiw* self, PlayState* play) {
    s16 screenPosX;
    s16 screenPosY;

    Actor_SetFocus(&self->actor, self->targetHeight);
    Actor_GetScreenPos(play, &self->actor, &screenPosX, &screenPosY);

    if ((self->actor.projectedPos.z < -20.0f) || !((screenPosX >= 0) && (screenPosX <= SCREEN_WIDTH)) ||
        (screenPosY < 0) || (screenPosY > SCREEN_HEIGHT)) {
        return false;
    }
    return true;
}

void EnAttackNiw_FlyAway(EnAttackNiw* self, PlayState* play) {
    if (!EnAttackNiw_IsOnScreen(self, play)) {
        Actor_Kill(&self->actor);
        return;
    }

    Math_SmoothStepToS(&self->actor.world.rot.x, self->targetRotX, 5, self->rotStep, 0);
    Math_ApproachF(&self->rotStep, 5000.0f, 1.0f, 100.0f);
    Math_ApproachF(&self->actor.velocity.y, 5.0f, 0.3f, 1.0f);
    EnAttackNiw_AnimateWingHead(self, play, NIW_ANIM_PECKING_AND_WAVING);
}
}
