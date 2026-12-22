/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ctower_Rot/z_bg_ctower_rot.c.
 * BgCtowerRot_SetupDoorClose and BgCtowerRot_Draw, in their own unit so the static init chain in z_bg_ctower_rot.cpp
 * stays as it is. `this` is `self`. IsNext takes 0 and Queue takes 1. */
#include "game/actors/Bg_Ctower_Rot/z_bg_ctower_rot.h"

extern "C" {

void BgCtowerRot_SetupDoorClose(BgCtowerRot* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        if (self->dyna.actor.params == BGCTOWERROT_STONE_DOOR_MAIN) {
            CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        }
        self->actionFunc = BgCtowerRot_DoorClose;
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}

// 0x4B1B1C, by the draw slot of the actor's profile (0x65C770, which holds BgCtowerRot_Init): draws the model with a
// copy of the actor's matrix, where mm draws display lists.
void BgCtowerRot_Draw(Actor* thisx, PlayState* play) {
    BgCtowerRot* self = (BgCtowerRot*)thisx;
    MtxF mtx;

    FUN_001fe8a0(&mtx, &self->dyna.actor.modelMtx);
    FUN_001fe898(self->model, &mtx);
    FUN_0020a898(self->model, 0);
}
}
