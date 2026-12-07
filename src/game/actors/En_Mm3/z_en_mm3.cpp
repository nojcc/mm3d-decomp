/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mm3/z_en_mm3.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d; func_80A6F2C8 inlines
 * func_80A6F22C, static here, and func_80A6F9C8, which MM3D also has out of line for func_80A6FEEC
 * (z_en_mm3_2.cpp). */
#include "game/actors/En_Mm3/z_en_mm3.h"

extern "C" {

static s32 func_80A6F22C(EnMm3* self) {
    s16 abs = BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.shape.rot.y);

    abs = ABS_ALT(abs);
    if (abs < 0x4000) {
        return true;
    }
    return false;
}

void func_80A6F9C8(EnMm3* self) {
    self->actionFunc = func_80A6F9DC;
}

void func_80A6F2C8(EnMm3* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, 0x278A, &self->actor);
        self->unk_2B4 = 0x278A;
        func_80A6F9C8(self);
    } else if (func_80A6F22C(self)) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }

    Math_SmoothStepToS(&self->headRot.x, 0, 5, 0x1000, 0x100);
    Math_SmoothStepToS(&self->headRot.y, 0, 5, 0x1000, 0x100);
    Math_SmoothStepToS(&self->torsoRot.x, 0, 5, 0x1000, 0x100);
    Math_SmoothStepToS(&self->torsoRot.y, 0, 5, 0x1000, 0x100);
}
}
