/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Elfgrp/z_en_elfgrp.c. Function body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and the parameter, which is declared as the EnElfgrp it is rather than cast from Actor; the sound id
 * is MM3D's, which already has SFX_FLAG off (include/z3Dsfx.h). */
#include "game/actors/En_Elfgrp/z_en_elfgrp.h"

extern "C" {

void EnElfgrp_Update(EnElfgrp* self, PlayState* play) {
    self->actionFunc(self, play);
    if (self->stateFlags & ELFGRP_STATE_3) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_FAIRY_GROUP_FRY);
    }
    if (self->timer != 0) {
        self->timer--;
    }
}

void func_80A3A484(EnElfgrp* self, PlayState* play) {
    if (self->timer == 0) {
        self->actionFunc = func_80A3A0F4;
        self->timer = 45;
    }
}

void func_80A3A0AC(EnElfgrp* self, PlayState* play) {
    if (!Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_100)) {
        self->actionFunc = EnElfgrp_DoNothing;
        CutsceneManager_Stop(self->actor.csId);
    }
}
}
