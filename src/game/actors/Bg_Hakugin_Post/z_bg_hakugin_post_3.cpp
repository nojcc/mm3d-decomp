/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Hakugin_Post/z_bg_hakugin_post.c.
 * func_80A9D434, in its own unit so the other post units' statics stay inlined. The candidate list calls this
 * func_80A9D260, which waits on csId; this one waits on additionalCsId. IsNext takes 0 and Queue takes 1. */
#include "game/actors/Bg_Hakugin_Post/z_bg_hakugin_post.h"

extern "C" {

void FUN_0046e1fc(BgHakuginPost* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->additionalCsId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->additionalCsId, &self->dyna.actor);
        self->unkFunc(self);
    } else {
        CutsceneManager_Queue(self->additionalCsId, 1);
    }
}
}
