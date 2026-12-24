/* armcc 5.04 b82 matched TU. */
/* FUN_00530378 (0x530378): frees the two models at +0xECC, the model at +0xED4 and the skeleton. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk530378 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2C];
    /* 0x224 */ SkelAnime skelAnime;
    /* 0x2B0 */ char unk_2B0[0xC1C];
    /* 0xECC */ void* models[2];
    /* 0xED4 */ void* model;
} Unk530378;

extern "C" {

void FUN_00530378(Unk530378* self) {
    FUN_004ff040(self, 2, self->models);
    if (self->model != NULL) {
        FUN_0020b8b8(FUN_001f1398(), self->model);
        self->model = NULL;
    }
    FUN_001fd148(&self->skelAnime);
}
}
