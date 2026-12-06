/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hakurock/z_en_hakurock.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the play argument MM3D's
 * EnHakurock_SpawnEffect also takes. */
#include "game/actors/En_Hakurock/z_en_hakurock.h"

extern "C" {

void EnHakurock_LargeStalactite_Wait(EnHakurock* self, PlayState* play) {
    if (EN_HAKUROCK_GET_TYPE(&self->actor) == EN_HAKUROCK_TYPE_NONE) {
        EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_STALACTITE_DESTROYED, play);
        EnHakurock_SetupWaitForSignal(self);
    }
}
}
