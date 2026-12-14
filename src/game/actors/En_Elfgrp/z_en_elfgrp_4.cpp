/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elfgrp/z_en_elfgrp.c.
 * func_80A3A4AC, in its own unit so the matched functions in the other fairy-group units are left alone.
 * `this` is `self`. The timer is 90 * 3 / 2 (mm's 90). */
#include "game/actors/En_Elfgrp/z_en_elfgrp.h"

extern "C" {

void func_80A3A484(EnElfgrp* self, PlayState* play); // 0x373B8C

void func_80A3A4AC(EnElfgrp* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_100)) {
        s32 cueId = play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_100)]->id;

        if (cueId == 3) {
            self->actionFunc = func_80A3A484;
            self->timer = 90 * 3 / 2;
        }
    }
}
}
