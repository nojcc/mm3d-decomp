/* armcc 5.04 b82 matched TU. */
/* FUN_003222d0 (0x3222D0): starts the next animation once this one ends. Written from the game's code. */
#include "global.h"

typedef struct Unk3222D0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ SkelAnime skel;
    /* 0x2E0 */ char unk_2E0[0x1F4];
    /* 0x4D4 */ void* action;
    /* 0x4D8 */ char unk_4D8[0x7D4];
    /* 0xCAC */ s16 anim;
} Unk3222D0;

extern "C" {

void FUN_003222d0(Unk3222D0* self, PlayState* play) {
    if (FUN_0022dc60(&self->skel, FUN_00240c08(&self->skel, (struct AnimationHeader*)D_0067746C[self->anim].animation),
                     2.0f / 3.0f)) {
        self->anim = 1;
        FUN_00503698(&self->skel, D_0067746C, 1);
        self->action = (void*)FUN_0035930c;
    }
}
}
