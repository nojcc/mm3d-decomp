/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Shutter/z_door_shutter.c.
 * func_808A1618, in its own unit so DoorShutter_SetupAction stays inlined into the matched functions.
 * `this` is `self`. */
#include "game/actors/Door_Shutter/z_door_shutter.h"

extern "C" {

static void DoorShutter_SetupAction(DoorShutter* self, DoorShutterActionFunc actionFunc) {
    self->actionFunc = actionFunc;
    self->unk_167 = 0;
}

void func_808A1618(DoorShutter* self, PlayState* play) {
    if ((self->slidingDoor.unk_15C == 0) &&
        !Flags_GetSwitch(play, DOORSHUTTER_GET_SWITCH_FLAG(&self->slidingDoor.dyna.actor))) {
        DoorShutter_SetupAction(self, func_808A1548);
    } else {
        func_808A1090(self, play);
    }
}
}
