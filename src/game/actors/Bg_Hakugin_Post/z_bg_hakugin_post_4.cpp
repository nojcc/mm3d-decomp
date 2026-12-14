/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Hakugin_Post/z_bg_hakugin_post.c.
 * func_80A9D260, in its own unit so the other post units' statics stay inlined. `this` is `self`.
 * IsNext takes 0 and Queue takes 1. */
#include "game/actors/Bg_Hakugin_Post/z_bg_hakugin_post.h"

extern "C" {

void FUN_0046e244(BgHakuginPost* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->csId, &self->dyna.actor);
        self->unkFunc(self);
    } else {
        CutsceneManager_Queue(self->csId, 1);
    }
}
}
