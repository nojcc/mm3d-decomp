/* armcc 5.04 b82 matched TU. */
/* FUN_0044d95c (0x44D95C): draws its model at the actor's matrix unless it runs FUN_0024c920. Written from the game's
 * code. */
#include "unk_44d95c.h"

extern "C" {

void FUN_0044d95c(Actor* thisx, PlayState* play) {
    Unk44D95C* self = (Unk44D95C*)thisx;
    void* model = self->model;

    if (model != NULL && self->actionFunc != FUN_0024c920) {
        FUN_001fe898(model, &thisx->modelMtx);
        FUN_0020a8b8(FUN_001eea40(), self->model, 0);
    }
}
}
