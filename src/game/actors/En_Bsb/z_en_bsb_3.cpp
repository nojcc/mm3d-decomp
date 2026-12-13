/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bsb/z_en_bsb.c.
 * func_80C0C238, in its own unit so func_80C0CCCC stays inlined in z_en_bsb.cpp.
 * MM3D's: no call to func_80C0BC30. CutsceneManager_IsNext takes 0 and Queue takes 1.
 * The dust runs when gameplayFrames is even. The end of the animation is FUN_0022dc60 of
 * animEndFrame at 2/3, and the setup it reaches is inlined: state 0, ChangeAnim(25, 0.0f),
 * then func_80C0C364. */
#include "game/actors/En_Bsb/z_en_bsb.h"

extern "C" {

void func_80C0C238(EnBsb* self, PlayState* play) {
    if (self->unk_02A4 == 0) {
        if (!CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_Queue(self->csId, 1);
            return;
        }
        CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
        self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
        Flags_SetSwitch(play, self->switchFlag1);
        self->unk_02A4 = 1;
    }

    if (self->unk_02A4 == 1) {
        if ((play->gameplayFrames % 2) == 0) {
            func_80C0B31C(play, self, &self->actor.world.pos);
        }
        Math_ApproachF(&self->actor.shape.shadowScale, 25.0f, 1.0f, 2.5f);
        if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
            self->unk_02A4 = 0;
            EnBsb_ChangeAnim(self, 25, 0.0f);
            self->actionFunc = func_80C0C364;
        }
    }
}
}
