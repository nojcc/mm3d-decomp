/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Knight/z_en_knight.c.
 * EnKnight_LowSwingEnd, in its own unit so the matched functions in the other knight units stay as they are.
 * `this` is `self`. The skeleton update is FUN_004cfab0. */
#include "game/actors/En_Knight/z_en_knight.h"

extern "C" {

void EnKnight_LowSwingEnd(EnKnight* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (self->timers[0] == 0) {
        EnKnight_SetupWait(self, play);
    }

    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.0f);
}
}
