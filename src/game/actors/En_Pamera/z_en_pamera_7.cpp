/* NON_MATCHING: the index 12 is materialised in r0 and copied to r2. The game materialises it in r2. */
/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pamera/z_en_pamera.c.
 * func_80BDA2E0, in its own unit so the other Pamela units' statics stay inlined.
 * `this` is `self`. The last frame is FUN_0022dc60 with 2.0f / 3.0f. The animation change records
 * animIndex and tail-calls Actor_ChangeAnimationByInfo2. */
#include "game/actors/En_Pamera/z_en_pamera.h"

extern "C" {

#ifdef NON_MATCHING
// 9 off, one long. Same as func_80BDA0FC: the index is materialised in r0 and copied to r2. The game
// materialises it in r2.
static void func_80BDA2E0_Change(EnPamera* self) {
    self->animIndex = PAMELA_ANIM_12;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnPameraAnimationInfo, PAMELA_ANIM_12);
}

void func_80BDA2E0(EnPamera* self, PlayState* play) {
    if (self->unk_31E == 1) {
        if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
            self->unk_31E = 0;
            func_80BDA2E0_Change(self);
        }
    }
}
#endif
}
