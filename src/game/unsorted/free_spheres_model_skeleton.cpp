/* armcc 5.04 b82 matched TU. */
/* FUN_0049d98c (0x49D98C): the actor's destroy: frees its spheres, its second model and its skeleton. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk49D98C {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skelAnime;
    /* 0x0284 */ char unk_0284[0x9DA];
    /* 0x0C5E */ s16 unk_0C5E;
    /* 0x0C60 */ char unk_0C60[0x1A8];
    /* 0x0E08 */ ColliderJntSph collider;
    /* 0x0E28 */ char unk_0E28[0x6A0];
    /* 0x14C8 */ void* model;
} Unk49D98C;

extern "C" {

extern void* D_0079A7E4[];

void FUN_0049d98c(Actor* thisx, PlayState* play) {
    Unk49D98C* self = (Unk49D98C*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    D_0079A7E4[self->unk_0C5E] = NULL;
    FUN_0020b8b8(FUN_001f1398(), self->model);
    self->model = NULL;
    FUN_001fd148(&self->skelAnime);
}
}
