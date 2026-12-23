/* armcc 5.04 b82 matched TU. */
/* FUN_003a2808 (0x3A2808): sets the frame of the eyes of one of its two faces and draws the skeleton. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk3A2808 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x904];
    /* 0x0AFC */ FaceAnimations faceAnims1;
    /* 0x0CEC */ char unk_0CEC[0x504];
    /* 0x11F0 */ FaceAnimations faceAnims2;
    /* 0x13E0 */ SkelAnime* skelAnime;
    /* 0x13E4 */ char unk_13E4[0xC];
    /* 0x13F0 */ s16 eyeIndex;
    /* 0x13F2 */ char unk_13F2[0x6];
    /* 0x13F8 */ u16 flags;
} Unk3A2808;

extern "C" {

void FUN_003a2808(Actor* thisx, PlayState* play) {
    Unk3A2808* self = (Unk3A2808*)thisx;

    if (self->flags & 8) {
        self->faceAnims1.FUN_0021b124(0, self->eyeIndex);
        self->faceAnims1.FUN_0021b098(play);
    } else {
        self->faceAnims2.FUN_0021b124(0, self->eyeIndex);
        self->faceAnims2.FUN_0021b098(play);
    }
    SkelAnime_DrawOpa(self->skelAnime, &thisx->modelMtx, (void*)FUN_002f075c, FUN_002bcf68, thisx, 0);
}
}
