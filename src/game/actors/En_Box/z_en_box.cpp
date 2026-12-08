/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Box/z_en_box.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, Flags_GetClearTemp as
 * FUN_00503ab4, and MM3D's second arguments to CutsceneManager_IsNext and CutsceneManager_Queue;
 * EnBox_SetupAction is static because MM3D inlines it. MM3D's counts are its 30 fps ones:
 * - EnBox_FallOnSwitchFlag counts the wait up while unk_1A0 > -17, where mm has unk_1A0 >= -11;
 * - EnBox_AppearSwitchFlag and EnBox_AppearOnRoomClear set unk_1A0 to -44, where mm sets -30. */
#include "game/actors/En_Box/z_en_box.h"

extern "C" {

static void EnBox_SetupAction(EnBox* self, EnBoxActionFunc func) {
    self->actionFunc = func;
}

void EnBox_FallOnSwitchFlag(EnBox* self, PlayState* play) {
    Actor_SetClosestSecretDistance(&self->dyna.actor, play);
    if (self->unk_1A0 >= 0) {
        EnBox_SetupAction(self, EnBox_Fall);
        FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
    } else if (self->unk_1A0 > -17) {
        self->unk_1A0++;
    } else if (Flags_GetSwitch(play, self->switchFlag)) {
        self->unk_1A0++;
    }
}

void EnBox_AppearSwitchFlag(EnBox* self, PlayState* play) {
    Actor_SetClosestSecretDistance(&self->dyna.actor, play);
    if (Flags_GetSwitch(play, self->switchFlag)) {
        if (CutsceneManager_IsNext(self->csId1, 0)) {
            CutsceneManager_StartWithPlayerCs(self->csId1, &self->dyna.actor);
            EnBox_SetupAction(self, func_80868AFC);
            self->unk_1A0 = -44;
        } else {
            CutsceneManager_Queue(self->csId1, 1);
        }
    }
}

void EnBox_AppearOnRoomClear(EnBox* self, PlayState* play) {
    Actor_SetClosestSecretDistance(&self->dyna.actor, play);
    if (FUN_00503ab4(play, self->dyna.actor.room)) {
        if (CutsceneManager_IsNext(self->csId1, 0)) {
            CutsceneManager_StartWithPlayerCs(self->csId1, &self->dyna.actor);
            Flags_SetClear(play, self->dyna.actor.room);
            EnBox_SetupAction(self, func_80868AFC);
            self->unk_1A0 = -44;
        } else {
            CutsceneManager_Queue(self->csId1, 1);
        }
    }
}
}
