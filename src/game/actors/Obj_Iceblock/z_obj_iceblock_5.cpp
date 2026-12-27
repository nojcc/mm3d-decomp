/* armcc 5.04 b82 matched TU. */
/* func_80A26BF8 (0x43EDD0): draws its four flames. Written from the game's code. */
#include "global.h"
#include "game/actors/Obj_Iceblock/z_obj_iceblock.h"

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
        Mtx_Scale(&self->dyna.actor.modelMtx, flame->unk_04, flame->unk_08, flame->unk_0C);
        FUN_001fe898((&self->model)[i], &self->dyna.actor.modelMtx);
        FUN_0020a898((&self->model)[i], 0);
    }
}
}
