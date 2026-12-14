/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dno/z_en_dno.c.
 * func_80A72438 in its own unit. MM3D does not check the race-started switch or set unk_454.
 * The idle-with-candle animation is index 14. `this` is `self`. */
#include "game/actors/En_Dno/z_en_dno.h"

extern "C" {

void func_80A72438(EnDno* self, PlayState* play) {
    self->unk_452 = 1;
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnDnoAnimationSpeedInfo, EN_DNO_ANIM_IDLE_WITH_CANDLE,
                                    &self->animIndex);
    self->actor.textId = 0;
    self->actionFunc = func_80A724B8;
}
}
