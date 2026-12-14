/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dkjail_Ivy/z_bg_dkjail_ivy.c.
 * BgDkjailIvy_WaitForCut. `this` is `self`. Queue takes 1, and the cutscene setup is inlined as the action store. */
#include "game/actors/Bg_Dkjail_Ivy/z_bg_dkjail_ivy.h"

extern "C" {

void BgDkjailIvy_WaitForCut(BgDkjailIvy* self, PlayState* play) {
    if (self->collider.base.acFlags & AC_HIT) {
        self->collider.base.acFlags &= ~AC_HIT;
        self->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
        self->actionFunc = BgDkjailIvy_BeginCutscene;
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
}
