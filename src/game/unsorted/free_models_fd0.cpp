/* armcc 5.04 b82 matched TU. */
/* FUN_003987e4 (0x3987E4): frees the model at +0xFD0, the sphere collider unless its kind is 1, and the skeleton.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk3987E4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xA0C];
    /* 0xC90 */ ColliderJntSph collider;
    /* 0xCB0 */ char unk_CB0[0x320];
    /* 0xFD0 */ void* model;
} Unk3987E4;

extern "C" {

void FUN_003987e4(Unk3987E4* self, PlayState* play) {
    FUN_0020b8b8(FUN_001f1398(), self->model);
    self->model = NULL;
    if (self->actor.params != 1) {
        Collider_DestroyJntSph(play, &self->collider);
    }
    FUN_001fd148(&self->skelAnime);
}
}
