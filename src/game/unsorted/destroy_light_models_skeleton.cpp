/* armcc 5.04 b82 matched TU. */
/* FUN_00323c54 (0x323C54): removes its light, then frees two models and the skeleton. Written from the game's code. */
#include "global.h"

typedef struct Unk323C54 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x820];
    /* 0xAA4 */ void* model1;
    /* 0xAA8 */ void* model2;
    /* 0xAAC */ char unk_AAC[0x68];
    /* 0xB14 */ struct LightNode* lightNode;
} Unk323C54;

extern "C" {

void FUN_00323c54(Unk323C54* self, PlayState* play) {
    FUN_001f1090(play, &play->lightCtx, self->lightNode);
    func_0048E654(&self->model1);
    func_0048E654(&self->model2);
    FUN_001fd148(&self->skelAnime);
}
}
