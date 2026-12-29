/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Shutter/z_door_shutter.c.
 * func_808A1548, in its own unit: z_door_shutter.cpp already inlines its own DoorShutter_SetupAction.
 * func_808A1478 and DoorShutter_SetupAction are static because the game inlines them. CutsceneManager_IsNext and
 * CutsceneManager_Queue take MM3D's second argument (0 and 1). */
#include "game/actors/Door_Shutter/z_door_shutter.h"

extern "C" {

#ifdef NON_MATCHING
void func_808A1548(DoorShutter* self, PlayState* play) {
    if (func_808A1478(self, play, 1.0f)) {
        if (Flags_GetSwitch(play, DOORSHUTTER_GET_SWITCH_FLAG(&self->slidingDoor.dyna.actor))) {
            self->csId = self->slidingDoor.dyna.actor.csId;
            if (CutsceneManager_IsNext(self->csId, 0)) {
                CutsceneManager_StartWithPlayerCs(self->csId, &self->slidingDoor.dyna.actor);
                DoorShutter_SetupAction(self, func_808A1784);
                self->unk_167 = -1;
            } else {
                CutsceneManager_Queue(self->csId, 1);
            }
        } else if (func_808A0E28(self, play) != 0) {
            Player* player = GET_PLAYER(play);

            player->doorType = PLAYER_DOORTYPE_TALKING;
            player->doorActor = &self->slidingDoor.dyna.actor;
            self->slidingDoor.dyna.actor.textId = 0x1800;
            func_80122F28(player);
        }
    }
}
#endif
}
