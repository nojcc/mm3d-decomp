/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ah/z_en_ah.c.
 * FUN_003481b0 (0x3481B0) is mm's func_80BD3118: plays animation 2, then 3 once that is over. MM3D's: a switch, the
 * on-frame test is FUN_004cfac0 with 1.0f / 1.5f, and it sets two of unk_2D8's bits. `this` is `self`. */
#include "game/actors/En_Ah/z_en_ah.h"

extern "C" {

void FUN_003481b0(EnAh* self, PlayState* play) {
    switch (self->unk_2FE) {
        case 0:
            FUN_0028f87c(self, 2);
            self->unk_2FE++;
            break;
        case 1:
            if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 1.0f / 1.5f)) {
                FUN_0028f87c(self, 3);
                self->unk_2FE++;
            }
            break;
    }
    self->unk_2D8 |= 9;
}
}
