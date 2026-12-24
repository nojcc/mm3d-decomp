/* armcc 5.04 b82 matched TU. */
/* FUN_0041d278 (0x41D278): draws the actor's skeleton, then calls FUN_004e9c44, whose first f32 the game never sets.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk41D278 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skel;
    /* 0x284 */ char unk_284[0x280];
    /* 0x504 */ char a[4];
    /* 0x508 */ char unk_508[0x8];
    /* 0x510 */ char b[4];
    /* 0x514 */ char unk_514[0xC];
    /* 0x520 */ char c[4];
    /* 0x524 */ char unk_524[0xE];
    /* 0x532 */ u16 d;
} Unk41D278;

extern "C" {

void FUN_0041d278(Unk41D278* self, PlayState* play) {
    f32 scale;

    SkelAnime_DrawOpa(&self->skel, &self->actor.modelMtx, NULL, NULL, &self->actor, 0);
    FUN_004e9c44(self, self->a, &self->actor.modelMtx, self->b, self->c, self->d, scale, 1.0f, 1.0f);
}
}
