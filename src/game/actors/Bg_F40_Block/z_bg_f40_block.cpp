/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_F40_Block/z_bg_f40_block.c. Function body as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and the parameter, which is declared as the BgF40Block it is rather than cast from Actor. */
#include "game/actors/Bg_F40_Block/z_bg_f40_block.h"

extern "C" {

void func_80BC4380(BgF40Block* self, PlayState* play) {
    if (Flags_GetSwitch(play, BGF40BLOCK_GET_SWITCH_FLAG(&self->dyna.actor))) {
        self->actionFunc = func_80BC4344;
    }
}

void BgF40Block_Update(BgF40Block* self, PlayState* play) {
    self->actionFunc(self, play);

    Math_Vec3f_Copy(&self->dyna.actor.focus.pos, &self->dyna.actor.world.pos);
}

void func_80BC4530(BgF40Block* self, PlayState* play) {
    if (!Flags_GetSwitch(play, BGF40BLOCK_GET_SWITCH_FLAG(&self->dyna.actor))) {
        self->actionFunc = func_80BC44F4;
    }
}
}
