/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Warp_Tag/z_en_warp_tag.c.
 * EnWarpTag_CheckDungeonKeepObject in its own unit. The collision comes from FUN_00334434 instead of
 * gWarpTagGoronTrialBaseCol, the draw and the object slot are stored before the mesh load, and func_003B9C2C
 * makes the model. */
#include "game/actors/En_Warp_Tag/z_en_warp_tag.h"

extern "C" {

void EnWarpTag_CheckDungeonKeepObject(EnWarptag* self, PlayState* play) {
    if (Object_IsLoaded(&play->objectCtx, self->dangeonKeepObjectSlot)) {
        self->actionFunc = EnWarpTag_WaitForPlayer;
        DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
        self->dyna.actor.objectSlot = self->dangeonKeepObjectSlot;
        self->dyna.actor.draw = EnWarpTag_Draw;
        DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 3));
        self->model = func_003B9C2C(&self->dyna.actor, play, 20, 1);
    }
}
}
