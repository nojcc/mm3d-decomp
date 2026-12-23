/* armcc 5.04 b82 matched TU. */
/* func_80A26BF8 (0x43EDD0): draws its four flames. Written from the game's code. */
#include "global.h"
#include "game/actors/Obj_Iceblock/z_obj_iceblock.h"

static inline void Scale(MtxF* mtx, f32 x, f32 y, f32 z) {
    mtx->mf[0][0] *= x;
    mtx->mf[1][0] *= x;
    mtx->mf[2][0] *= x;
    mtx->mf[0][1] *= y;
    mtx->mf[1][1] *= y;
    mtx->mf[2][1] *= y;
    mtx->mf[0][2] *= z;
    mtx->mf[1][2] *= z;
    mtx->mf[2][2] *= z;
}

extern "C" {

void func_80A26BF8(ObjIceblock* self, PlayState* play) {
    Vec3s rot;
    s32 i;

    rot.z = 0;
    for (i = 0; i < 4; i++) {
        ObjIceBlockUnkStruct* flame = &self->unk_1B4[i];

        rot.x = flame->unk_00;
        rot.y = flame->unk_02;
        FUN_001f0738(&self->dyna.actor.modelMtx, self->dyna.actor.world.pos, &rot);
        Scale(&self->dyna.actor.modelMtx, flame->unk_04, flame->unk_08, flame->unk_0C);
        FUN_001fe898((&self->model)[i], &self->dyna.actor.modelMtx);
        FUN_0020a898((&self->model)[i], 0);
    }
}
}
