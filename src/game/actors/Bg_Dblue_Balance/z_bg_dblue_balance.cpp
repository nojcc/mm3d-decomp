/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Dblue_Balance/z_bg_dblue_balance.c. Function bodies unchanged but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Bg_Dblue_Balance/z_bg_dblue_balance.h"

extern "C" {

void func_80B8335C(BgDblueBalance* self, PlayState* play) {
    if (!Flags_GetSwitch(play, BGDBLUEBALANCE_GET_SWITCH_FLAG(&self->dyna.actor))) {
        self->unk_228 = -0x14;
        func_80B833A8(self);
    }
}

void func_80B8330C(BgDblueBalance* self, PlayState* play) {
    self->isSwitchPressed = DynaPolyActor_IsSwitchPressed(&self->dyna);
    self->isHeavySwitchPressed = DynaPolyActor_IsHeavySwitchPressed(&self->dyna);
}
#ifdef NON_MATCHING
// 3 words off: the decremented unk_17E goes to r1 in the game, r0 here.
void func_80B83518(BgDblueBalance* self, PlayState* play) {
    self->isSwitchFlagSet = Flags_GetSwitch(play, BGDBLUEBALANCE_GET_SWITCH_FLAG(&self->dyna.actor));

    self->actionFunc(self, play);

    if (self->unk_17F == 2) {
        self->unk_17E--;
        if (self->unk_17E <= 0) {
            CutsceneManager_Stop(self->dyna.actor.csId);
            self->unk_17F = 0;
        }
    } else if ((self->unk_17F != 0) && (self->unk_17F == 1)) {
        if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
            self->unk_17F = 2;
            self->unk_17E = 120;
        } else {
            CutsceneManager_Queue(self->dyna.actor.csId, 1);
        }
    }
    self->isSwitchFlagSet2 = self->isSwitchFlagSet;
}
#endif
}
