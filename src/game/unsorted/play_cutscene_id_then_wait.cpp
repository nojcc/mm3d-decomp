/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Invadepoh/z_en_invadepoh.c.
 * FUN_004ff9ac (0x4FF9AC) is mm's EnInvadepoh_InvasionHandler_StartIntroCutscene. MM3D's: the cutscene lasts 240
 * frames, 1.5 times mm's 160, and the cutscene id is play's unk_10FD4. */
#include "game/actors/En_Invadepoh/z_en_invadepoh.h"

extern "C" {

void FUN_004ff9ac(Actor* thisx, PlayState* play) {
    EnInvadepoh* self = (EnInvadepoh*)thisx;

    if (self->timer > 0) {
        self->timer--;
    } else if (CutsceneManager_IsNext(play->unk_10FD4, 0)) {
        CutsceneManager_StartWithPlayerCs(play->unk_10FD4, &self->actor);
        play->unk_10EF4 = INVASION_STATE_ACTIVE;
        self->timer = 240;
        self->actionFunc = FUN_004f8064;
    } else {
        CutsceneManager_Queue(play->unk_10FD4, 1);
    }
}
}
