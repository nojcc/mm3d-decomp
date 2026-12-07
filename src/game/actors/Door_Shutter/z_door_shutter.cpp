/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Shutter/z_door_shutter.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, Flags_GetClearTemp as
 * FUN_00503ab4, and MM3D's second arguments to CutsceneManager_IsNext and CutsceneManager_Queue;
 * DoorShutter_SetupAction is static because MM3D inlines it. */
#include "game/actors/Door_Shutter/z_door_shutter.h"

extern "C" {

static void DoorShutter_SetupAction(DoorShutter* self, DoorShutterActionFunc actionFunc) {
    self->actionFunc = actionFunc;
    self->unk_167 = 0;
}

void func_808A0F88(DoorShutter* self, PlayState* play) {
    if (Flags_GetClear(play, self->slidingDoor.dyna.actor.room) ||
        FUN_00503ab4(play, self->slidingDoor.dyna.actor.room)) {
        self->csId = self->slidingDoor.dyna.actor.csId;
        if (self->doorType == DOORSHUTTER_TYPE_7) {
            if (self->csId != CS_ID_NONE) {
                self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
            }
        }

        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->csId, &self->slidingDoor.dyna.actor);
            Flags_SetClear(play, self->slidingDoor.dyna.actor.room);
            DoorShutter_SetupAction(self, func_808A1784);
            self->unk_167 = -1;
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    } else if (func_808A0E28(self, play) != 0) {
        Player* player = GET_PLAYER(play);

        player->doorType = PLAYER_DOORTYPE_TALKING;
        player->doorActor = &self->slidingDoor.dyna.actor;
        self->slidingDoor.dyna.actor.textId = 0x1801;
        func_80122F28(player);
    }
}
}
