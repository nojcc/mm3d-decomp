/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Roomtimer/z_obj_roomtimer.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * ObjRoomtimer_Init (0x488968) reaches the actor through thisx throughout, where mm's has both names.
 * func_80973D3C is NON_MATCHING: the clear test is FUN_00503ab4 and Queue's second argument is 1,
 * but armcc predicates the timer store and uses one base for both timer accesses. The game branches
 * and loads the timer through two bases, with a nop before func_80169EFC. */
#include "game/actors/Obj_Roomtimer/z_obj_roomtimer.h"

extern "C" {

void ObjRoomtimer_Init(Actor* thisx, PlayState* play) {
    ObjRoomtimer* self = (ObjRoomtimer*)thisx;

    self->switchFlag = ROOMTIMER_GET_SWITCH_FLAG(thisx);
    thisx->params &= 0x1FF;

    if (thisx->params != 0x1FF) {
        thisx->params = CLAMP_MAX(thisx->params, 500);
    }
    self->actionFunc = func_80973CD8;
}

void func_80973CD8(ObjRoomtimer* self, PlayState* play) {
    if (self->actor.params != 0x1FF) {
        Interface_StartTimer(TIMER_ID_MINIGAME_2, self->actor.params);
    }
    Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_PROP);
    self->actionFunc = func_80973D3C;
}

#ifdef NON_MATCHING
// The timer store is predicated and both timer accesses share one base. The game branches, and the
// stopped and off checks load the timer through two different bases.
void func_80973D3C(ObjRoomtimer* self, PlayState* play) {
    if (FUN_00503ab4(play, self->actor.room)) {
        if (self->actor.params != 0x1FF) {
            gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_STOP;
        }
        CutsceneManager_Queue(self->actor.csId, 1);
        self->actionFunc = func_80973DE0;
    } else if ((self->actor.params != 0x1FF) && (gCommonData.timerStates[TIMER_ID_MINIGAME_2] == TIMER_STATE_OFF)) {
        Audio_PlaySfx(NA_SE_OC_ABYSS);
        func_80169EFC(play);
        Actor_Kill(&self->actor);
    }
}
#endif
}
