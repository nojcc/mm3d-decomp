/* armcc 5.04 b82 matched TU. */
/* FUN_004aa088 (0x4AA088): sets up its collision and model, and takes the next block number. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/Obj_Skateblock/z_obj_skateblock.h"

extern "C" {

void FUN_004aa088(ObjSkateblock* self, PlayState* play) {
    s32 i;

    Actor_ProcessInitChain(&self->dyna.actor, D_0068BDC0);
    DynaPolyActor_Init(&self->dyna, 1);
    DynaPolyActor_LoadMesh(play, &self->dyna, (struct CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    FUN_001f4fec(&self->dyna.actor, play, &self->model, 15, NULL);
    self->actionFunc = func_80A22334;
    for (i = 0; i < 4; i++) {
        self->unk_222[i] = 0;
    }
    self->dyna.actor.velocity.y = 0.0f;
    self->unk_214 = 0.0f;
    self->unk_270 = play->unk_F05C;
    play->unk_F05C = (play->unk_F05C + 1) & 0x1F;
}
}
