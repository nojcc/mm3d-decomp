/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dodongo/z_en_dodongo.c.
 * func_808786C8, in its own unit so func_80876B08 stays a call. `this` is `self`.
 * unk_304 is compared with 2. A finished skeleton update tails to func_80876B08. */
#include "game/actors/En_Dodongo/z_en_dodongo.h"

extern "C" {

void func_808786C8(EnDodongo* self, PlayState* play) {
    if (self->unk_304 == 2) {
        func_80876DC4(self, play);
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        func_80876B08(self, play);
    }
}
}
