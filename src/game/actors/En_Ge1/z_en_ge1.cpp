/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ge1/z_en_ge1.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnGe1_Update
 * calls the frame-scaled FUN_001f7488 where mm calls Rand_S16Offset, and FUN_002130a4 (CollisionCheck_SetOC), and
 * passes thisx to Actor_UpdateBgCheckInfo where mm passes &this->picto.actor (the same pointer; the game keeps that
 * argument register for it). */
#include "game/actors/En_Ge1/z_en_ge1.h"

extern "C" {

void EnGe1_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnGe1* self = (EnGe1*)thisx;

    if (self->actor.draw != NULL) {
        Collider_UpdateCylinder(&self->actor, &self->collider);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
    if (!(self->stateFlags & GERUDO_WHITE_STATE_DISABLE_MOVEMENT)) {
        Actor_MoveWithGravity(&self->actor);
    }
    Actor_UpdateBgCheckInfo(play, thisx, 40.0f, 25.0f, 40.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);
    self->actionFunc(self, play);
    self->torsoRot.x = self->torsoRot.y = self->torsoRot.z = 0;

    if (DECR(self->blinkTimer) == 0) {
        self->blinkTimer = FUN_001f7488(60, 60);
    }

    self->eyeIndex = self->blinkTimer;
    if (self->eyeIndex >= 3) {
        self->eyeIndex = 0;
    }
}
}
