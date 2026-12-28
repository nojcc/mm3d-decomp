/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Part/z_en_part.c.
 * `this` is `self`. mm's EnPart_Destroy is empty. MM3D's frees the skeleton (0x363FD8), clears the word unk_28C
 * points to when FUN_0023a764 finds the parent (0x363FDC), and frees unk_1F8 (0x364004). */
#include "game/actors/En_Part/z_en_part.h"

extern "C" {
void EnPart_Destroy(Actor* thisx, PlayState* play) {
    EnPart* self = (EnPart*)thisx;

    FUN_001fd148(&self->skelAnime);
    if (FUN_0023a764(&play->actorCtx, self->actor.parent, self->unk_290)) {
        *self->unk_28C = 0;
    }
    FUN_001dace8(D_0072F7F0, self->unk_1F8);
}
}
