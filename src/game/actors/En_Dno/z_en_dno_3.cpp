/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dno/z_en_dno.c.
 * func_80A71B04 in its own unit. The grieve animation is index 19. `this` is `self`. */
#include "game/actors/En_Dno/z_en_dno.h"

extern "C" {

void func_80A71B04(EnDno* self, PlayState* play) {
    self->unk_452 = 0;
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnDnoAnimationSpeedInfo, EN_DNO_ANIM_GRIEVE, &self->animIndex);
    self->actionFunc = EnDno_DoNothing;
}
}
