/* armcc 5.04 b82 matched TU. */
/* FUN_00369780 (0x369780): sets the frame of its eyes from a table, hides a part of the model in one state, turns it
 * and draws the skeleton. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Tk/z_en_tk.h"

typedef struct Unk369780 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x814];
    /* 0xA98 */ FaceAnimations faceAnims;
    /* 0xC88 */ char unk_C88[0x4];
    /* 0xC8C */ s8 unk_C8C;
    /* 0xC8D */ char unk_C8D[0x11];
    /* 0xC9E */ s16 eyeIndex;
    /* 0xCA0 */ char unk_CA0[0x50];
    /* 0xCF0 */ s16 yaw;
} Unk369780;

extern "C" {

void FUN_00369780(Actor* thisx, PlayState* play) {
    Unk369780* self = (Unk369780*)thisx;

    self->faceAnims.FUN_0021b124(0, D_00686248[self->eyeIndex]);
    self->faceAnims.FUN_0021b098(play);
    if (self->unk_C8C == 2) {
        FUN_0021aa14(self->skelAnime.model, 2);
    }
    FUN_00226120(&thisx->modelMtx, 1, BINANG_TO_RAD(self->yaw));
    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, (void*)FUN_004ac700, FUN_0048c7a4, thisx, 0);
}
}
