/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Knight/z_en_knight.c.
 * EnKnight_Dead, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. Igos and both lackeys live on PlayState. When Igos's first timer is 0, all three are killed. */
#include "game/actors/En_Knight/z_en_knight.h"

extern "C" {

void EnKnight_Dead(EnKnight* self, PlayState* play) {
    if ((self == play->sIgosInstance) && (self->timers[0] == 0)) {
        Actor_Kill(&self->actor);
        Actor_Kill(&play->sThinKnightInstance->actor);
        Actor_Kill(&play->sWideKnightInstance->actor);
    }
}
}
