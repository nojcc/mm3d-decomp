/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ik/z_en_ik.c: EnIk_IsChangingAction, with EnIk_SetupBlock inlined. MM3D's differences: the
 * animation is an index, and the guard lasts 30 frames (mm's 20). */
#include "game/actors/En_Ik/z_en_ik.h"

extern "C" {

static inline void EnIk_SetupBlock(EnIk* self) {
    self->actor.speed = 0.0f;
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)6, 2.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)6), 2, -2.0f);
    self->timer = 30;
    self->actionFunc = EnIk_Block;
}

s32 EnIk_IsChangingAction(EnIk* self, PlayState* play) {
    if (self->drawArmorFlags != 0 && self->actionFunc != EnIk_Block &&
        func_800BE184(play, &self->actor, 100.0f, 0x2710, 0x4000, self->actor.shape.rot.y)) {
        EnIk_SetupBlock(self);
        return true;
    }
    return false;
}
}
