/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dblue_Movebg/z_bg_dblue_movebg.c.
 * func_80A2A688. Its own file, so the other units' statics stay inlined.
 * MM3D's: the platform sinks 60 at 2 a frame, and the cutscene stop is predicated. */
#include "game/actors/Bg_Dblue_Movebg/z_bg_dblue_movebg.h"

extern "C" {

void func_80A2A688(BgDblueMovebg* self, PlayState* play) {
    self->unk_180--;
    if (self->unk_180 <= 0) {
        CutsceneManager_Stop(self->csIdList[0]);
    }
    if (Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y - 60.0f, 2.0f) &&
        (self->unk_180 <= 0)) {
        Actor_Kill(&self->dyna.actor);
    }
}
}
