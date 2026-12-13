/* armcc 5.04 b82. NON_MATCHING: see EnMinideath_Return. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Minideath/z_en_minideath.c.
 * EnMinideath_Return, in its own unit so the one-caller statics in z_en_minideath.cpp stay inlined.
 * The distance, yaw and pitch are FUN_004f8534, FUN_004e81c4 and FUN_004e81bc. The intro setup is inlined. */
#include "game/actors/En_Minideath/z_en_minideath.h"

extern "C" {

static void EnMinideath_UpdateCrowdState(EnMinideath* self, s32 crowdParent) {
    if (self->crowdState != crowdParent) {
        self->crowdState = crowdParent;
        if (crowdParent == true) {
            self->actor.parent->params++;
        } else {
            self->actor.parent->params--;
        }
    }
}

static void EnMinideath_SetupIntro3(EnMinideath* self) {
    s32 i;

    self->actor.speed = 0.0f;
    EnMinideath_UpdateCrowdState(self, true);
    for (i = 0; i < MINIDEATH_NUM_EFFECTS; i++) {
        self->effects[i].timer = 0;
    }
    self->actionFunc = EnMinideath_Intro3;
}

#ifdef NON_MATCHING
// 5 off, same length. The speed factor is held in s0 where the game holds it in s1 and preloads 6.0.
void EnMinideath_Return(EnMinideath* self, PlayState* play) {
    f32 distToParent = FUN_004f8534(&self->actor, &self->actor.parent->focus.pos);
    f32 velocityFactor = distToParent * (1.0f / 60.0f);

    if (velocityFactor > 1.0f) {
        velocityFactor = 1.0f;
    }
    Math_StepToF(&self->actor.speed, 6.0f * velocityFactor, 0.5f);
    Math_ScaledStepToS(&self->actor.shape.rot.y, FUN_004e81c4(&self->actor, &self->actor.parent->focus.pos), 0x800);
    Math_ScaledStepToS(&self->actor.shape.rot.x, FUN_004e81bc(&self->actor, &self->actor.parent->focus.pos), 0x800);
    if (distToParent < 30.0f) {
        EnMinideath_SetupIntro3(self);
    }
}
#endif
}
