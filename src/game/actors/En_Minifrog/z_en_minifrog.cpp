/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Minifrog/z_en_minifrog.c. Function bodies unchanged but for `this`, which is `self` in C++
 * as in zeldaret/oot3d. */
#include "game/actors/En_Minifrog/z_en_minifrog.h"

extern "C" {

void EnMinifrog_UpdateMissingFrog(Actor* thisx, PlayState* play) {
    EnMinifrog* self = (EnMinifrog*)thisx;
    EnMinifrog* missingFrog;

    missingFrog = self->frog;
    if ((missingFrog != NULL) && (missingFrog->actor.home.rot.z == (self->actor.params & 0xF))) {
        missingFrog->frog = self;
    }
}
}
