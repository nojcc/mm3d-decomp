/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zos/z_en_zos.c.
 * func_80BBC298 in its own unit: it calls func_80BBAFFC, which z_en_zos.cpp defines. The steps are 133 and 20
 * (mm's 200 and 30, times 2/3), the clamp is above 1000 to 1000 (mm: above 999 to 999), and it stores 0 where
 * mm stores -1. */
#include "game/actors/En_Zos/z_en_zos.h"

extern "C" {

void func_80BBC298(EnZos* self, PlayState* play) {
    func_80BBAFFC(self, play);

    if (self->unk_2BC < 799) {
        self->unk_2BC += 133;
    } else {
        self->unk_2BC += 20;
    }

    if (self->unk_2BC > 1000) {
        self->unk_2BC = 1000;
    }

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_515)) {
        if (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_515)]->id == 1) {
            self->actionFunc = func_80BBC37C;
            self->unk_2BC = 0;
        }
    } else {
        self->actionFunc = func_80BBC37C;
        self->unk_2BC = 0;
    }
}
}
