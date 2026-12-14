/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Niw/z_en_niw.c.
 * EnNiw_Upset, in its own unit so the statics in the other units stay inlined. `this` is `self`.
 * The timers are 30 frames a second: 100, 60 and 10 become 150, 90 and 15. */
#include "game/actors/En_Niw/z_en_niw.h"

extern "C" {

void EnNiw_Upset(EnNiw* self, PlayState* play) {
    self->sfxTimer1 = 100 * 3 / 2;
    if (self->cuccoStormTimer == 0) {
        self->cuccoStormTimer = 60 * 3 / 2;
        self->unkTimer24C = 10 * 3 / 2;
        self->nextAnimIndex = NIW_ANIM_FREEZE;
        self->niwState = NIW_STATE_ANGRY2;
        self->actionFunc = EnNiw_SetupCuccoStorm;
    }
    EnNiw_AnimateWingHead(self, play, self->nextAnimIndex);
}
}
