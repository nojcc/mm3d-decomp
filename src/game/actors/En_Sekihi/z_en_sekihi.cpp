/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Sekihi/z_en_sekihi.c: FUN_00431bd4, mm's EnSekihi_Update by the update slot of
 * the actor's profile (0x682D00). `this` is `self`. */
#include "game/actors/En_Sekihi/z_en_sekihi.h"

extern "C" {

void FUN_00431bd4(Actor* thisx, PlayState* play) {
    EnSekihi* self = (EnSekihi*)thisx;

    self->actionFunc(self, play);
}
}
