/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test5/z_en_test5.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, the parameter, which is declared
 * as the EnTest5 it is rather than cast from Actor, and the (f32) casts on xLength and zLength, left to the implicit
 * conversion; EnTest5_SetupAction is static here because MM3D inlines it. */
#include "game/actors/En_Test5/z_en_test5.h"

extern "C" {

static void EnTest5_SetupAction(EnTest5* self, EnTest5ActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void EnTest5_Init(EnTest5* self, PlayState* play2) {
    PlayState* play = play2;
    WaterBox* waterBox;
    f32 ySurface;

    // If not spawned above a water source, immediately despawn
    if (!BgCheck_GetWaterSurfaceNoBgIdAlt(play, &play->colCtx, self->actor.world.pos.x, self->actor.world.pos.z,
                                          &ySurface, &waterBox)) {
        Actor_Kill(&self->actor);
        return;
    }

    Math_Vec3s_ToVec3f(&self->minPos, &waterBox->minPos);
    self->xLength = waterBox->xLength;
    self->zLength = waterBox->zLength;

    EnTest5_SetupAction(self, EnTest5_HandleBottleAction);
}
}
