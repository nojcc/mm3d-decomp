/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Roomtimer/z_obj_roomtimer.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Obj_Roomtimer/z_obj_roomtimer.h"

extern "C" {

void func_80973CD8(ObjRoomtimer* self, PlayState* play) {
    if (self->actor.params != 0x1FF) {
        Interface_StartTimer(TIMER_ID_MINIGAME_2, self->actor.params);
    }
    Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_PROP);
    self->actionFunc = func_80973D3C;
}
}
