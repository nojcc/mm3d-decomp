/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dblue_Waterfall/z_bg_dblue_waterfall.c.
 * func_80B8484C, with func_80B83D04 and func_80B83D58 inlined. mm's `this` is `self`; the unused `pad` is mm's
 * (line 356). MM3D's:
 * sp1C is multiplied by 3 / 2 and rounded, for 30 frames a second (0x311A70 to 0x311A7C). */
#include "game/actors/Bg_Dblue_Waterfall/z_bg_dblue_waterfall.h"

extern "C" {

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

static s32 func_80B83D58(Actor* thisx, PlayState* play) {
    BgDblueWaterfall* self = (BgDblueWaterfall*)thisx;

    if (Flags_GetSwitch(play, BGDBLUEWATERFALL_GET_SWITCH_FLAG(&self->actor))) {
        return false;
    }
    return true;
}

void func_80B8484C(BgDblueWaterfall* self, PlayState* play) {
    s32 pad;
    s32 temp = func_80B83D04(self, play);
    s32 sp1C = self->actor.home.rot.z * 10 * 3.0f * 0.5f + 0.5f;

    if (temp) {
        self->unk_19E = 0;
        self->unk_19F = 255;
        self->unk_1A0 = 0;
        self->collider.dim.radius = 55;
        self->collider.dim.height = 150;
        self->collider.dim.yShift = -150;
        self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    } else {
        self->unk_19E = 255;
        self->unk_19F = 0;
        self->unk_1A0 = 0;
        self->collider.dim.radius = 50;
        self->collider.dim.height = 740;
        self->collider.dim.yShift = -740;
        self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    }

    if ((sp1C != 0) && !func_80B83D58(&self->actor, play)) {
        self->unk_19C = sp1C;
    } else {
        self->unk_19C = 0;
    }

    self->unk_1A3 = false;
    self->actionFunc = FUN_005838b0;
}
}
