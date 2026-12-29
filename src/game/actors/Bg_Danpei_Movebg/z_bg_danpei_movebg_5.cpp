/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Danpei_Movebg/z_bg_danpei_movebg.c. func_80AF746C.
 * `this` is `self`. Its own copy of func_80AF705C, which the other units already inline. */
#include "game/actors/Bg_Danpei_Movebg/z_bg_danpei_movebg.h"

extern "C" {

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
