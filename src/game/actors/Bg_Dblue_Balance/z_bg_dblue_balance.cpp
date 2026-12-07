/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Dblue_Balance/z_bg_dblue_balance.c. Function bodies unchanged but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d, and MM3D's models in BgDblueBalance_Destroy: it frees unk_2DC, then type 3's
 * eight models at unk_2E4 or else unk_2E0 (func_0048E654), before mm's pointer clearing. Its
 * BGDBLUEBALANCE_GET_300 reads thisx, where mm's reads &this->dyna.actor (the same pointer; this is how the game
 * schedules the prologue). */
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

void BgDblueBalance_Destroy(Actor* thisx, PlayState* play) {
    s32 pad;
    BgDblueBalance* self = (BgDblueBalance*)thisx;
    s32 sp1C = BGDBLUEBALANCE_GET_300(thisx);

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);

    func_0048E654(&self->unk_2DC);
    if (sp1C == 3) {
        s32 i;

        for (i = 0; i < 8; i++) {
            func_0048E654(&self->unk_2E4[i]);
        }
    } else {
        func_0048E654(&self->unk_2E0);
    }

    if (sp1C == 0) {
        if (self->unk_15C != NULL) {
            self->unk_15C->unk_164 = NULL;
        }
        if (self->unk_160 != NULL) {
            self->unk_160->unk_164 = NULL;
        }
    } else if (sp1C == 1) {
        if (self->unk_164 != NULL) {
            self->unk_164->unk_15C = NULL;
        }
    } else if (sp1C == 2) {
        if (self->unk_164 != NULL) {
            self->unk_164->unk_160 = NULL;
        }
    }
}
}
