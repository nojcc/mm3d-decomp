/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Moon_Stone/z_obj_moon_stone.c.
 * func_80C0662C (0x4FE3F0), as mm's. A unit of its own: the game calls it from func_80C0670C. */
#include "game/actors/Obj_Moon_Stone/z_obj_moon_stone.h"

extern "C" {

void func_80C0662C(ObjMoonStone* self) {
    self->actionFunc = func_80C06640;
}
}
