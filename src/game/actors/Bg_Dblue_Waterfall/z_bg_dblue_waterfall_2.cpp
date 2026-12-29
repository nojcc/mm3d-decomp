/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dblue_Waterfall/z_bg_dblue_waterfall.c.
 * func_80B84AEC is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/Bg_Dblue_Waterfall/z_bg_dblue_waterfall.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the timer is 90, and the fountain's sound follows. About 9 words off: the game keeps the actor in one more
// register (0x341A64).
static s32 func_80B83D04(BgDblueWaterfall* self, PlayState* play) {
    s32 phi_v1;
    s32 sp18 = BGDBLUEWATERFALL_GET_100(&self->actor);

    if (Flags_GetSwitch(play, BGDBLUEWATERFALL_GET_SWITCH_FLAG(&self->actor))) {
        phi_v1 = true;
    } else {
        phi_v1 = false;
    }
    return phi_v1 ^ sp18;
}

static void func_80B83D94(BgDblueWaterfall* self, PlayState* play) {
    s32 switchFlag = BGDBLUEWATERFALL_GET_SWITCH_FLAG(&self->actor);
    s32 sp1C = BGDBLUEWATERFALL_GET_100(&self->actor);
    s32 phi_v0;

    if (Flags_GetSwitch(play, switchFlag)) {
        phi_v0 = true;
    } else {
        phi_v0 = false;
    }

    if (phi_v0 != sp1C) {
        if (phi_v0) {
            Flags_UnsetSwitch(play, switchFlag);
        } else {
            Flags_SetSwitch(play, switchFlag);
        }
    }
}

static void func_80B83E1C(BgDblueWaterfall* self, PlayState* play) {
    s32 switchFlag = BGDBLUEWATERFALL_GET_SWITCH_FLAG(&self->actor);
    s32 sp1C = BGDBLUEWATERFALL_GET_100(&self->actor);
    s32 phi_v0;

    if (Flags_GetSwitch(play, switchFlag)) {
        phi_v0 = true;
    } else {
        phi_v0 = false;
    }

    if (phi_v0 == sp1C) {
        if (phi_v0) {
            Flags_UnsetSwitch(play, switchFlag);
        } else {
            Flags_SetSwitch(play, switchFlag);
        }
    }
}

static void func_80B84EF0(BgDblueWaterfall* self, PlayState* play) {
    self->unk_19C = 90;
    self->unk_19E = 0;
    self->unk_19F = 255;
    self->unk_1A0 = 0;
    self->actionFunc = func_80B84F20;
}

static void func_80B84B9C(BgDblueWaterfall* self, PlayState* play) {
    self->unk_19C = 90;
    self->unk_19E = 255;
    self->unk_19F = 0;
    self->unk_1A0 = 0;
    self->actionFunc = FUN_002882ac;
}

void func_80B84AEC(BgDblueWaterfall* self, PlayState* play) {
    s32 sp20;

    if (CutsceneManager_IsNext(self->csId, 0)) {
        sp20 = func_80B83D04(self, play);
        CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
        self->unk_1A3 = true;
        if (sp20) {
            func_80B83D94(self, play);
            func_80B84EF0(self, play);
        } else {
            func_80B83E1C(self, play);
            func_80B84B9C(self, play);
        }
    } else {
        CutsceneManager_Queue(self->csId, 1);
    }

    if (self->unk_19E > 128) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_FOUNTAIN);
    }
}
#endif
}
