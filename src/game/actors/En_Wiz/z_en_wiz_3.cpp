/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wiz/z_en_wiz.c.
 * EnWiz_Dead. `this` is `self`. The spin is absent: yOffset steps down by 100 until it is 0. The function ends
 * in Actor_MoveWithGravity. switchFlag >= 0 is mm's > SWITCH_FLAG_NONE. */
#include "game/actors/En_Wiz/z_en_wiz.h"

extern "C" {

void EnWiz_Dead(EnWiz* self, PlayState* play) {
    s32 i;

    if (self->actor.shape.yOffset == 0.0f) {
        self->actor.shape.yOffset = 0.0f;
    } else {
        self->actor.shape.yOffset -= 100.0f;
    }
    Math_SmoothStepToS(&self->angularVelocity, 0, 0xA, 0xBB8, 0x14);
    if (self->angularVelocity < 0x1E) {
        Math_SmoothStepToS(&self->alpha, 0, 10, 30, 20);
        for (i = 0; i < self->platformCount; i++) {
            Math_SmoothStepToS(&self->ghostAlpha[i], 0, 10, 30, 20);
        }

        self->action = EN_WIZ_ACTION_BURST_INTO_FLAMES;
    }

    if (self->alpha < 30) {
        EnWiz_SelectPlatform(self, play);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 50, NA_SE_EN_EXTINCT);
        Actor_Kill(&self->actor);
        if (self->switchFlag >= 0) {
            Flags_SetSwitch(play, self->switchFlag);
        }
    }

    Actor_MoveWithGravity(&self->actor);
}
}
