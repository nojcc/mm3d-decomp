/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.c.
 * func_808BE22C. Its own unit: z_en_dekunuts.cpp defines func_808BDF60 static and inlines it into matched
 * functions. The game tails to the out-of-line copy at 0x37CADC. `this` is `self`.
 * SkelAnime_Update is FUN_004cfab0 and Animation_OnFrame(skel, 0.0f) is FUN_004cfac0(skel, 0.0f, 2/3). */
#include "game/actors/En_Dekunuts/z_en_dekunuts.h"

extern "C" {

void func_808BDF60(EnDekunuts* self); // 0x37CADC

void func_808BE22C(EnDekunuts* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3)) {
        if (self->unk_190 != 0) {
            self->unk_190--;
        }
    }

    if (self->unk_190 == 0) {
        func_808BDF60(self);
    }
}
}
