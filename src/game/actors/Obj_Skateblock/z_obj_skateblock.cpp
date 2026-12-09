/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Skateblock/z_obj_skateblock.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - FUN_004aa130 (mm's ObjSkateblock_Destroy) then frees the block's model with FUN_004d196c(self, &self->model, NULL);
 * - ObjSkateblock_Update's parameter is declared as the ObjSkateblock it is rather than cast from Actor, and mm's
 *   file-level D_80A22A10 is PlayState's unk_F058 in MM3D;
 * - func_80A22308 clears unk_222 (mm's unk_172) with one memset (mm: four stores, [1], [2], [3] then [0]) and also
 *   zeroes unk_214 (mm's unk_164) after velocity.y. */
#include "game/actors/Obj_Skateblock/z_obj_skateblock.h"

extern "C" {

void FUN_004aa130(Actor* thisx, PlayState* play) {
    ObjSkateblock* self = (ObjSkateblock*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->model, NULL);
}

void ObjSkateblock_Update(ObjSkateblock* self, PlayState* play) {
    play->unk_F058 &= ~(1 << self->unk_270);
    self->actionFunc(self, play);
    self->unk_271 &= ~2;
}

void func_80A22308(ObjSkateblock* self) {
    self->actionFunc = func_80A22334;
    memset(self->unk_222, 0, sizeof(self->unk_222));
    self->dyna.actor.velocity.y = 0.0f;
    self->unk_214 = 0.0f;
}
}
