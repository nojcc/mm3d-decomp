/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Composer/z_en_po_composer.c.
 * FUN_004a30d4 is mm's EnPoComposer_Roll. `this` is `self`. MM3D's: the frames are tested at 2/3 speed (0x4A3104), the
 * footsteps need mainAlpha.a (0x4A310C), which mm has as eyeColor.a in a union, and
 * it plays 0x1000446 all the time (0x4A3138) and hands SfxStopMgr::FUN_0022398c a value for it that falls from 1 to 0
 * towards frame 650 of the cutscene, clamped before the manager is reached (0x4A3148 to 0x4A3198). */
#include "game/actors/En_Po_Composer/z_en_po_composer.h"

extern "C" {

void FUN_004a30d4(EnPoComposer* self, PlayState* play) {
    f32 value;

    if (self->unk_A9A == 0) {
        if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
            self->unk_A9A++;
            Actor_PlaySfx(&self->actor, 0x10006CA);
            FUN_004e39d8(&self->skelAnime, sEnPoComposerAnimationInfo, 10);
        }
    } else if (FUN_004cfac0(&self->skelAnime, 1.0f, 2.0f / 3.0f) && (self->mainAlpha.a > 32)) {
        if (self->unk_A9A == 1) {
            Actor_PlaySfx(&self->actor, 0x1000A22);
            self->unk_A9A = 2;
        } else {
            Actor_PlaySfx(&self->actor, 0x1000A23);
            self->unk_A9A = 1;
        }
    }

    Actor_PlaySfx(&self->actor, 0x1000446);
    value = (650 - play->csCtx.curFrame) * 2.0f * 0.01f;
    value = CLAMP(value, 0.0f, 1.0f);
    SfxStopMgr::Get().FUN_0022398c(0x1000446, value);
}
}
