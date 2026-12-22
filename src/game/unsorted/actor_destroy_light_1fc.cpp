/* armcc 5.04 b82 matched TU. */
/* FUN_001f1078 (0x1F1078): an actor's destroy function that only removes its light (at +0x1FC) from the light
 * context, through FUN_001f1090, where mm calls LightContext_RemoveLight. Written from the game's code. */
#include "global.h"

typedef struct Unk1F1078 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ LightNode* unk_1FC;
} Unk1F1078;

extern "C" {

void FUN_001f1078(Actor* thisx, PlayState* play) {
    Unk1F1078* self = (Unk1F1078*)thisx;

    FUN_001f1090(play, &play->lightCtx, self->unk_1FC);
}
}
