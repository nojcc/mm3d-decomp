/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ik/z_en_ik.c: EnIk_SetupWalk, EnIk_TakeOutAxe and EnIk_EndHorizontalAttack (FUN_00444140).
 * MM3D's differences: the animations are indices, EnIk_SetupWalk clears unk_E84, and EnIk_TakeOutAxe tests for the
 * other animation first. */
#include "global.h"
#include "game/actors/En_Ik/z_en_ik.h"

extern "C" {

void EnIk_SetupWalk(EnIk* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)10, -4.0f);
    self->actor.speed = 0.9f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = FUN_0057389c;
    self->unk_E84 = 0;
}

void EnIk_TakeOutAxe(EnIk* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        if (self->skelAnime.unk_3C.animation != (struct AnimationHeader*)1) {
            FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)1, (self->drawArmorFlags == 0) ? 1.0f : 1.5f, 0.0f,
                         FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)1), 3, 0.0f);
        } else {
            EnIk_CheckActions(self, play);
        }
    }
}

void FUN_00444140(EnIk* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        EnIk_CheckActions(self, play);
    }
}
}
