/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Goron_Oyu/z_bg_goron_oyu.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; BgGoronOyu_UpdateWaterBoxInfo
 * and func_80B40080 are static because MM3D inlines them. */
#include "game/actors/Bg_Goron_Oyu/z_bg_goron_oyu.h"

extern "C" {

static void func_80B40080(BgGoronOyu* self) {
    self->unk_17E = 1;
    self->actionFunc = func_80B400C8;
}

static void BgGoronOyu_UpdateWaterBoxInfo(BgGoronOyu* self, PlayState* play) {
    WaterBox* waterBox;
    f32 ySurface;

    if (BgCheck_GetWaterSurfaceNoBgIdAlt(play, &play->colCtx, self->dyna.actor.world.pos.x,
                                         self->dyna.actor.world.pos.z, &ySurface, &waterBox)) {
        Math_Vec3s_ToVec3f(&self->waterBoxPos, &waterBox->minPos);
        self->waterBoxXLength = waterBox->xLength;
        self->waterBoxZLength = waterBox->zLength;
    }
}

void func_80B40160(BgGoronOyu* self, PlayState* play) {
    Math_StepToF(&self->unk_164, 0.0f, 0.2f);
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y - self->unk_164;
    BgGoronOyu_UpdateWaterBoxInfo(self, play);

    if (self->unk_164 <= 0.0f) {
        CutsceneManager_Stop(self->initCsId);
        self->unk_164 = 0.0f;
        func_80B40080(self);
    }

    Audio_PlaySfx_AtPos(&D_80B40780, NA_SE_EV_WATER_LEVEL_DOWN);
}
}
