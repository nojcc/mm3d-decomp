/* armcc 5.04 b82 matched TU. */
/* FUN_0044e360 (0x44E360): turns around and draws its skeleton, outside of some of the game's states. Written from the
 * game's code. */
#include "global.h"
#include "copy_vec3f.h"

typedef struct Unk44E360 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x4B88];
    /* 0x4D80 */ SkelAnime skelAnime;
    /* 0x4E0C */ char unk_4E0C[0x1020];
    /* 0x5E2C */ s32 unk_5E2C;
    /* 0x5E30 */ char unk_5E30[0x32A4];
    /* 0x90D4 */ u8 unk_90D4;
} Unk44E360;

extern "C" {

void FUN_0044e360(Actor* thisx, PlayState* play) {
    Unk44E360* self = (Unk44E360*)thisx;

    if (self->unk_5E2C >= 0 && play->unk_F0E4->unk_6798 == 0 &&
        (FUN_0023d63c(play) == 0 || FUN_0023d63c(play) == 3 || self->unk_90D4)) {
        FUN_00226120(&thisx->modelMtx, 1, M_PIf);
        CopyVec3f(&thisx->focus.pos, &thisx->world.pos);
        SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, NULL, FUN_004131f0, thisx, 0);
    }
}
}
