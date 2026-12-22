/* armcc 5.04 b82 matched TU. */
/* func_80A26B74 (0x43EEC0): draws the ice block, or its water once that has risen. Written from the game's code. */
#include "game/actors/Obj_Iceblock/z_obj_iceblock.h"

extern "C" {

void func_80A26B74(ObjIceblock* self, PlayState* play) {
    if ((self->dyna.actor.params & 1) && self->unk_2B4 > 0.0f) {
        FUN_001fe898(self->waterModel, &self->dyna.actor.modelMtx);
        FUN_0020a898(self->waterModel, 0);
    } else {
        FUN_001fe898(self->model, &self->dyna.actor.modelMtx);
        FUN_0020a898(self->model, 0);
    }
}
}
