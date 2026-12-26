/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ig/z_en_ig.c. FUN_002eed4c (mm's func_80BF1A60).
 * `this` is `self`.
 * MM3D's: the frame test is FUN_004cfac0 of the end frame and 2/3. */
#include "game/actors/En_Ig/z_en_ig.h"

extern "C" {

void FUN_002eed4c(EnIg* self, PlayState* play) {
    if (self->unk_3F4 == 0) {
        EnIg_ChangeAnim(self, 4);
        self->unk_3F4++;
    } else if ((self->unk_3F4 == 1) && FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
        EnIg_ChangeAnim(self, 5);
        self->unk_3F4++;
    }
}
}
