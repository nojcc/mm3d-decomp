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
void func_80A3A398(EnElfgrp* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        self->actionFunc = func_80A3A274;
        Flags_UnsetSwitch(play, ENELFGRP_GET_SWITCH_FLAG_PARAMS(&self->actor));

        if (self->stateFlags & ELFGRP_STATE_1) {
            Item_Give(play, ITEM_MASK_GREAT_FAIRY);
        }

        if (self->stateFlags & ELFGRP_STATE_2) {
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_GREAT_SPIN_ATTACK);
        }

        if (self->stateFlags & ELFGRP_STATE_4) {
            Item_Give(play, ITEM_SWORD_GREAT_FAIRY);
        }

        self->stateFlags &= ~ELFGRP_STATE_3;
    } else if (self->actor.xzDistToPlayer < 350.0f) {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#ifdef NON_MATCHING
// 2 words off: the game loads func_80A3A4AC into r1 for its store, r0 here.
void func_80A3A520(EnElfgrp* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_103)) {
        self->actionFunc = EnElfgrp_DoNothing;
    } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        self->actionFunc = func_80A3A4AC;
        Flags_SetSwitch(play, ENELFGRP_GET_SWITCH_FLAG_PARAMS(&self->actor));

        if (self->stateFlags & ELFGRP_STATE_1) {
            Item_Give(play, ITEM_MASK_GREAT_FAIRY);
        }

        if (ENELFGRP_GET_SWITCHFLAG_ROT(&self->actor) != 0) {
            Flags_SetSwitch(play, ENELFGRP_GET_SWITCHFLAG_ROT(&self->actor));
        }
    } else if (self->actor.xzDistToPlayer < 350.0f) {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#endif
}
