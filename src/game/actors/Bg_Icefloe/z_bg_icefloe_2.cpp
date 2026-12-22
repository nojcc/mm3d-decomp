/* armcc 5.04 b82 matched TU. */
/* FUN_003f0ec4 (0x3F0EC4): removes its collision, takes itself out of the play state's three ice floes, and frees its
 * model. Written from the game's code. */
#include "global.h"

typedef struct Unk3F0EC4 {
    /* 0x0 */ DynaPolyActor dyna;
    /* 0x20C */ void* model;
} Unk3F0EC4;

extern "C" {

void FUN_003f0ec4(Actor* thisx, PlayState* play) {
    Unk3F0EC4* self = (Unk3F0EC4*)thisx;
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    play->sIcefloeNumberSpawned--;
    if (play->sIcefloeSpawnedInstances[0] == (struct BgIcefloe*)self) {
        play->sIcefloeSpawnedInstances[0] = NULL;
    } else if (play->sIcefloeSpawnedInstances[1] == (struct BgIcefloe*)self) {
        play->sIcefloeSpawnedInstances[1] = NULL;
    } else if (play->sIcefloeSpawnedInstances[2] == (struct BgIcefloe*)self) {
        play->sIcefloeSpawnedInstances[2] = NULL;
    }
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
        self->model = NULL;
    }
}
}
