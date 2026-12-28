/* armcc 5.04 b82 matched TU. */
/* FUN_003f0f44 (0x3F0F44): as mm's ObjKepnKoya_Init: sets it up with its model and collision. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/Bg_Lbfshot/z_bg_lbfshot.h"

extern "C" {

void FUN_003f0f44(BgLbfshot* self, PlayState* play) {
    Actor_ProcessInitChain(&self->dyna.actor, D_0065DFFC);
    self->dyna.actor.cullingVolumeDistance = 4000.0f;
    self->model = func_003B9C2C(&self->dyna.actor, play, 0, 1);
    DynaPolyActor_Init(&self->dyna, 1);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    self->dyna.actor.unk_020[0] |= 8;
}
}
