/* armcc 5.04 b82 matched TU. */
/* FUN_004d1908 (0x4D1908): removes the light and frees the skeleton and the model. Written from the game's code. */
#include "global.h"

typedef struct Unk4D1908 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skel;
    /* 0x288 */ char unk_288[0x548];
    /* 0x7D0 */ void* unk_7D0;
    /* 0x7D4 */ void* unk_7D4;
    /* 0x7D8 */ ColliderCylinder collider;
    /* 0x830 */ char unk_830[0xA8];
    /* 0x8D8 */ LightNode* light;
} Unk4D1908;

extern "C" {

void FUN_004d1908(Unk4D1908* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->collider);
    LightContext_RemoveLight(play, &play->lightCtx, self->light);
    FUN_001fd148(&self->skel);
    FUN_0020b8b8(FUN_001f1398(), self->unk_7D0);
    self->unk_7D0 = NULL;
    FUN_004d196c(self, &self->unk_7D4, NULL);
}
}
