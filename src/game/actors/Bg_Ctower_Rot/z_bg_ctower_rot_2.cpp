/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ctower_Rot/z_bg_ctower_rot.c.
 * BgCtowerRot_SetupDoorClose, in its own unit so the static init chain in z_bg_ctower_rot.cpp stays as it is.
 * `this` is `self`. IsNext takes 0 and Queue takes 1. */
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
}
