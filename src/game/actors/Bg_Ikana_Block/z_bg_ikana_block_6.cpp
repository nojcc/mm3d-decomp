/* armcc 5.04 b82 matched TU. */
/* FUN_00495d08 (0x495D08): sets up its collision and model, and starts func_80B7F034. Written from the game's code. */
#include "global.h"
#include "game/actors/Bg_Ikana_Block/z_bg_ikana_block.h"

extern "C" {

static inline void func_80B7F00C(BgIkanaBlock* self) {
    self->unk_22C &= ~7;
    self->unk_22D = 60;
    self->actionFunc = func_80B7F034;
}

void FUN_00495d08(BgIkanaBlock* self, PlayState* play) {
    Actor_ProcessInitChain(&self->dyna.actor, D_0065D2BC);
    DynaPolyActor_Init(&self->dyna, 1);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_001f4fec(&self->dyna.actor, play, &self->model, 15, 0);
    self->unk_224 = self->dyna.actor.shape.rot;
    func_80B7ED54(self);
    func_80B7F00C(self);
}
}
