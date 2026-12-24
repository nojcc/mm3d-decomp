/* armcc 5.04 b82 matched TU. */
/* FUN_002e7230 (0x2E7230): frees the colliders, the effect, the models and the skeleton. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk2E7230 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skel;
    /* 0x0284 */ void* unk_0284;
    /* 0x0288 */ char slots[4];
    /* 0x028C */ char unk_028C[0x1F4];
    /* 0x0480 */ ColliderCylinder a;
    /* 0x04D8 */ ColliderCylinder b;
    /* 0x0530 */ char unk_0530[0x7FC];
    /* 0x0D2C */ s32 effect;
    /* 0x0D30 */ char unk_0D30[0x788];
    /* 0x14B8 */ void* body;
} Unk2E7230;

extern "C" {

void FUN_002e7230(Unk2E7230* self, PlayState* play) {
    Collider_DestroyCylinder(play, &self->a);
    Collider_DestroyCylinder(play, &self->b);
    Effect_Destroy(play, self->effect);
    FUN_0020b8b8(FUN_001f1398(), self->body);
    self->body = NULL;
    if (self->unk_0284 != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->unk_0284);
        self->unk_0284 = NULL;
    }
    FUN_001fdb54(self->slots);
    FUN_001fd148(&self->skel);
}
}
