/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bbfall/z_en_bbfall.c.
 * EnBbfall_Dead in its own unit: z_en_bbfall.cpp inlines its statics. Math_Vec3f_Sum is FUN_001ee1dc.
 * The piece's fall is gravity times 2/3, and the burst takes func_800B3030's extra argument 11. */
#include "game/actors/En_Bbfall/z_en_bbfall.h"

extern "C" {

void EnBbfall_Dead(EnBbfall* self, PlayState* play) {
    s32 i;

    self->timer--;
    Math_SmoothStepToS(&self->actor.world.rot.z, 0x4000, 4, 0x1000, 0x400);

    if (self->timer == 0) {
        for (i = 0; i < BUBBLE_BODYPART_MAX; i++) {
            func_800B3030(play, &self->bodyPartsPos[i], &gZeroVec3f, &gZeroVec3f, 40, 7, 2, 11);
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->bodyPartsPos[i], 11, NA_SE_EN_EXTINCT);
        }

        Actor_Kill(&self->actor);
        return;
    }

    for (i = 0; i < BUBBLE_BODYPART_MAX; i++) {
        FUN_001ee1dc(&self->bodyPartsPos[i], &self->bodyPartsVelocity[i], &self->bodyPartsPos[i]);
        self->bodyPartsVelocity[i].y += self->actor.gravity * (2.0f / 3.0f);
    }
}
}
