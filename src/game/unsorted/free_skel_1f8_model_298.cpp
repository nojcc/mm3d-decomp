/* armcc 5.04 b82 matched TU. */
/* FUN_002041bc (0x2041BC): frees the skeleton at +0x1F8, then the model at +0x298. Written from the game's code. */
#include "global.h"

typedef struct Unk2041BC {
    /* 0x0 */ char unk_0[0x1F8];
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x14];
    /* 0x298 */ void* model;
} Unk2041BC;

extern "C" {

void FUN_002041d8(void* model); // 0x2041D8

void FUN_002041bc(Unk2041BC* self) {
    FUN_001fd148(&self->skelAnime);
    FUN_002041d8(self->model);
}
}
