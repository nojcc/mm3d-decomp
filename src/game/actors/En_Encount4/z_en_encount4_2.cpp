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
}
