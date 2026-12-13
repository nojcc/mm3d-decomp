/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Danpei_Movebg/z_bg_danpei_movebg.c. func_80AF746C.
 * `this` is `self`. Its own copy of func_80AF705C, which the other units already inline. */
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

void func_80AF746C(BgDanpeiMovebg* self, PlayState* play) {
    self->flags = func_80AF705C(self, self->flags);
    if (!(self->flags & (DANPEI_MOVEBG_FLAG_8 | DANPEI_MOVEBG_FLAG_10))) {
        if (self->actorPath.flags & ACTOR_PATHING_MOVE_BACKWARDS) {
            self->actionFunc = func_80AF7354;
        } else {
            self->actionFunc = func_80AF71FC;
        }
    }
}
}
