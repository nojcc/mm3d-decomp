/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kame/z_en_kame.c.
 * EnKame_Damaged, in its own unit so the one-caller statics in the other snapper units stay inlined.
 * `this` is `self`. The struggle setup is inlined, and it stores the speed before the collider flags. */
#include "game/actors/En_Kame/z_en_kame.h"

extern "C" {

void EnKame_Damaged(EnKame* self, PlayState* play) {
    if (SkelAnime_Update(&self->snapperSkelAnime)) {
        EnKame_SetupStruggle(self);
    }
}
}
