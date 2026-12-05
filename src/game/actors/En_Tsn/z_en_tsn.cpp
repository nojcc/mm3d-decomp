/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tsn/z_en_tsn.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Tsn/z_en_tsn.h"

extern "C" {

void EnTsn_Seahorse_RemoveFromFishbowl(EnTsn* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        Message_StartTextbox(play, 0x107D, NULL);
        Actor_Kill(&self->actor);
    }
}
}
