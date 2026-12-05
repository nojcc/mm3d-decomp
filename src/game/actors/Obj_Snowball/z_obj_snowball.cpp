/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Snowball/z_obj_snowball.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Obj_Snowball/z_obj_snowball.h"

extern "C" {

void func_80B02D58(ObjSnowball* self, PlayState* play) {
    s32 temp_v0 = func_800A8150(OBJSNOWBALL_GET_SWITCH_FLAG(&self->actor));

    if (temp_v0 >= 0) {
        Item_DropCollectible(play, &self->actor.home.pos, (OBJSNOWBALL_GET_7F00(&self->actor) << 8) | temp_v0);
    }
}
}
