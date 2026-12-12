/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Hakugin_Post/z_bg_hakugin_post.c.
 * func_80A9CCA0. func_80A9D1E0 is inlined. The cutscene length it falls back to is 90, mm's 60 times 1.5.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Bg_Hakugin_Post/z_bg_hakugin_post.h"

extern "C" {

#ifdef NON_MATCHING
// 9 off, same size. The focus copies and the action store are scheduled together; the game stores focus.x,
// then focus.y, then focus.z with a writeback that reaches the action function.
static void func_80A9D1E0(BgHakuginPost* self, BgHakuginPostFunc unkFunc, f32 arg2, s16 csLength, s16 csId) {
    self->unkFunc = unkFunc;
    self->csId = csId;
    self->csLength = CutsceneManager_GetLength(csId);
    if (self->csLength < 0) {
        self->csLength = csLength;
    }
    CopyF32(&self->dyna.actor.focus.pos.x, &self->dyna.actor.home.pos.x);
    self->dyna.actor.focus.pos.y = self->unk_16C + arg2;
    CopyF32(&self->dyna.actor.focus.pos.z, &self->dyna.actor.home.pos.z);
    self->actionFunc = func_80A9D260;
}

void func_80A9CCA0(BgHakuginPost* self, PlayState* play) {
    if (self->unk_174 != 0) {
        func_80A9D1E0(self, func_80A9CD00, (self->unk_164 - self->dyna.actor.home.pos.y) + 100.0f, 90,
                      self->dyna.actor.csId);
    }
}
#endif
}
