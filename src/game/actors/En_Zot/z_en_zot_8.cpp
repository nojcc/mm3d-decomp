/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zot/z_en_zot.c.
 * EnZot_Destroy, in its own unit so the statics in z_en_zot.cpp stay inlined. `this` is `self`.
 * Type 8 (params & 0x1F) clears WEEKEVENTREG_41_20. MM3D then frees the three slots at 0xB68 and the skeleton. */
#include "game/actors/En_Zot/z_en_zot.h"

extern "C" {

void FUN_001fdb54(void* arg);

void EnZot_Destroy(Actor* thisx, PlayState* play) {
    EnZot* self = (EnZot*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    if ((self->actor.params & 0x1F) == 8) {
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_41_20);
    }
    FUN_001fdb54(&self->unk_B68);
    FUN_001fd148(&self->skelAnime);
}
}
