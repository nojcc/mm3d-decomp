/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Egol/z_en_egol.c.
 * EnEgol_Destroy, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. The two colliders are at 0x5E8 and 0x528, and the skeleton is freed with FUN_001fd148. */
#include "game/actors/En_Egol/z_en_egol.h"

extern "C" {

s32 Collider_DestroyTris(PlayState* play, ColliderTris* tris);

void EnEgol_Destroy(Actor* thisx, PlayState* play) {
    EnEgol* self = (EnEgol*)thisx;

    Collider_DestroyTris(play, &self->unk_5E8);
    Collider_DestroyJntSph(play, &self->unk_528);
    FUN_001fd148(&self->skelAnime);
}
}
