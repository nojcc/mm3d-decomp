/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Roomtimer/z_obj_roomtimer.c. func_80973DE0.
 * `this` is `self`.
 * MM3D's: CutsceneManager_IsNext takes 0 and CutsceneManager_Queue takes 1. */
#include "game/actors/Obj_Roomtimer/z_obj_roomtimer.h"

extern "C" {

void func_80973DE0(ObjRoomtimer* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        Flags_SetClear(play, self->actor.room);
        Flags_SetSwitch(play, self->switchFlag);
        if (CutsceneManager_GetLength(self->actor.csId) != -1) {
            CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        }
        Actor_Kill(&self->actor);
        return;
    }
    CutsceneManager_Queue(self->actor.csId, 1);
}
}
