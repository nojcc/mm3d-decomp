/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Encount4/z_en_encount4.c.
 * func_809C3FD8 in its own unit so it does not reschedule func_809C42A8. The timer is 150 (mm's 100, scaled to
 * 30 frames a second). The switch test is >= 0: mm's > -1 compiles to a negative compare. */
#include "game/actors/En_Encount4/z_en_encount4.h"

extern "C" {

void func_809C3FD8(EnEncount4* self, PlayState* play) {
    Actor* actor;

    self->unk_14E = 0;
    if ((self->switchFlag >= 0) && Flags_GetSwitch(play, self->switchFlag)) {
        self->timer = 150;
        self->actionFunc = func_809C464C;
    } else {
        actor = play->actorCtx.actorLists[ACTORCAT_BOSS].head;
        while (actor != NULL) {
            if (actor->id != ACTOR_EN_BSB) {
                actor = actor->next;
                continue;
            }

            self->captainKeeta = (EnBsb*)actor;
            self->actionFunc = func_809C4078;
            break;
        }
    }
}

#ifdef NON_MATCHING
// EnEncount4_Init: 9 off, register allocation: the game loads params into r0 and sets the 0x100 base from self (r4)
// first; armcc loads it into r1 and computes the shift in r3.
void EnEncount4_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnEncount4* self = (EnEncount4*)thisx;

    self->unk_148 = ENCOUNT4_GET_F000(thisx);
    self->switchFlag = ENCOUNT4_GET_SWITCH_FLAG(thisx);
    if (self->switchFlag == ENCOUNT4_SWITCH_FLAG_NONE) {
        self->switchFlag = SWITCH_FLAG_NONE;
    }
    if ((self->switchFlag >= 0) && Flags_GetSwitch(play, self->switchFlag)) {
        Actor_Kill(&self->actor);
        return;
    }

    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = func_809C3FD8;
}
#endif
}
