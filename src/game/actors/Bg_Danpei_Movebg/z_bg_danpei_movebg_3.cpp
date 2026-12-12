/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Danpei_Movebg/z_bg_danpei_movebg.c.
 * func_80AF70FC in its own unit, with its own copy of func_80AF705C, which the matched functions already
 * inline. The on-top checks are FUN_00486ee4 and FUN_004ec7dc. */
#include "game/actors/Bg_Danpei_Movebg/z_bg_danpei_movebg.h"

#define NA_SE_EV_SINK_WOOD_FLOOR 0x10003CF
#define NA_SE_EV_REBOUND_WOOD_FLOOR 0x10003D0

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

void func_80AF70FC(BgDanpeiMovebg* self, PlayState* play) {
    self->flags = func_80AF705C(self, self->flags);
    if (self->flags & (DANPEI_MOVEBG_FLAG_4 | DANPEI_MOVEBG_FLAG_8)) {
        if (self->flags & DANPEI_MOVEBG_FLAG_4) {
            self->flags |= DANPEI_MOVEBG_FLAG_2;
        }
        self->actionFunc = func_80AF71FC;
    } else if (self->flags & DANPEI_MOVEBG_FLAG_10) {
        if (!(self->prevFlags & DANPEI_MOVEBG_FLAG_10)) {
            Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_SINK_WOOD_FLOOR);
        }
        Math_SmoothStepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y - 8.0f, 1.0f, 2.0f, 0.01f);
    } else {
        if (self->prevFlags & DANPEI_MOVEBG_FLAG_10) {
            Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_REBOUND_WOOD_FLOOR);
        }
        Math_SmoothStepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y, 1.0f, 2.0f, 0.01f);
    }
}
}
