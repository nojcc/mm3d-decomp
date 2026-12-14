/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Shutter/z_door_shutter.c.
 * func_808A1C50, in its own unit so the matched functions in the other door units are left alone.
 * `this` is `self`. The wait is 30 * 3 / 2 (mm's 30). */
#include "game/actors/Door_Shutter/z_door_shutter.h"

#define PLAYER_CSACTION_115 115

extern "C" {

void func_808A1C50(DoorShutter* self, PlayState* play) {
    if (self->unk_167++ > 30 * 3 / 2) {
        if (GET_PLAYER(play)->csAction == PLAYER_CSACTION_115) {
            Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_END);
        }
        DoorShutter_SetupDoor(self, play);
    }
}
}
