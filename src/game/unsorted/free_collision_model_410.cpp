/* armcc 5.04 b82 matched TU. */
/* FUN_0031cff8 (0x31CFF8): frees the collision, the model at +0x410, the block at +0x420 and the skeleton. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk31CFF8 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ SkelAnime skelAnime;
    /* 0x29C */ char unk_29C[0x174];
    /* 0x410 */ void* model;
    /* 0x414 */ char unk_414[0xC];
    /* 0x420 */ char unk_420[4];
} Unk31CFF8;

extern "C" {

void FUN_0031cff8(Unk31CFF8* self, PlayState* play) {
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_0020b8b8(FUN_001f1398(), self->model);
    self->model = NULL;
    FUN_005ef2bc(self->unk_420);
    FUN_001fd148(&self->skelAnime);
}
}
