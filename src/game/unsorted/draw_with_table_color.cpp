/* armcc 5.04 b82 matched TU. */
/* FUN_003f7cc0 (0x3F7CC0): sets the color of the skeleton's material from a table and draws it. FUN_004d8958
 * (0x4D8958): sets the color of the skeleton's material from a table and draws it. Written from the game's code. */
#include "global.h"

typedef struct Unk3F7CC0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x848];
    /* 0xACC */ s32 colorIndex;
} Unk3F7CC0;

typedef struct Unk4D8958 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x828];
    /* 0xAAC */ s32 colorIndex;
} Unk4D8958;

extern "C" {

void FUN_003f7cc0(Unk3F7CC0* self, PlayState* play) {
    FUN_002c0dd8(&self->skelAnime, 0, 0, &D_006243E0[self->colorIndex], 1);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_00395ba0,
                      (SkelAnimePostLimbDrawMtx)FUN_003cd220, &self->actor, 0);
}

void FUN_004d8958(Unk4D8958* self, PlayState* play) {
    FUN_002c0dd8(&self->skelAnime, 0, 0, &D_006246EC[self->colorIndex], 1);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, NULL, &self->actor, 0);
}
}
