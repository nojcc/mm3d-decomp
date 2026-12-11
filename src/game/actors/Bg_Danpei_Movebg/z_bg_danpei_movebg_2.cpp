/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Danpei_Movebg/z_bg_danpei_movebg.c.
 * func_80AF72F8 in its own unit so it does not reschedule the matched functions in z_bg_danpei_movebg.cpp.
 * func_80AF705C is inlined. The two on-top checks are FUN_00486ee4 and FUN_004ec7dc, and the Deku form is
 * gCommonData.save.playerForm. */
#include "game/actors/Bg_Danpei_Movebg/z_bg_danpei_movebg.h"

extern "C" {

static u16 func_80AF705C(BgDanpeiMovebg* self, u16 flags) {
    u16 newFlags = flags & ~(DANPEI_MOVEBG_FLAG_4 | DANPEI_MOVEBG_FLAG_8 | DANPEI_MOVEBG_FLAG_10);

    if (FUN_00486ee4(&self->dyna) && (self->flags & DANPEI_MOVEBG_FLAG_1)) {
        newFlags |= DANPEI_MOVEBG_FLAG_4;
    }
    if (FUN_004ec7dc(&self->dyna)) {
        if (gCommonData.save.playerForm == PLAYER_FORM_DEKU) {
            newFlags |= DANPEI_MOVEBG_FLAG_8;
        } else {
            newFlags |= DANPEI_MOVEBG_FLAG_10;
        }
    }
    return newFlags;
}

void func_80AF72F8(BgDanpeiMovebg* self, PlayState* play) {
    self->flags = func_80AF705C(self, self->flags);
    if (!(self->flags & (DANPEI_MOVEBG_FLAG_4 | DANPEI_MOVEBG_FLAG_8 | DANPEI_MOVEBG_FLAG_10))) {
        self->actorPath.flags |= ACTOR_PATHING_MOVE_BACKWARDS;
        self->dyna.actor.speed = 2.0f;
        self->actionFunc = func_80AF7354;
    }
}
}
