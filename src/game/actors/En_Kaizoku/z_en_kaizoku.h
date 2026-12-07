// The Gerudo pirate fighter. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.h, as far as it is used. mm's PictoActor is the actor here; MM3D's
// fields sit 0xB28 bytes after mm's.
#ifndef MM3D_Z_EN_KAIZOKU_H
#define MM3D_Z_EN_KAIZOKU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define KAIZOKU_BODYPART_MAX 15

typedef struct EnKaizoku {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xBE6];
    /* 0xDDE */ s16 iceTimer;
    /* 0xDE0 */ s16 drawDmgEffTimer;
    /* 0xDE2 */ s16 drawDmgEffType;
    /* 0xDE4 */ char unk_DE4[0x1C];
    /* 0xE00 */ u8 animationsDisabled;
    /* 0xE01 */ char unk_E01[0x37];
    /* 0xE38 */ Vec3f bodyPartsPos[KAIZOKU_BODYPART_MAX];
} EnKaizoku;

void EnKaizoku_ReactToPlayer(EnKaizoku* self, PlayState* play, s16 arg2); // 0x3B6BCC
void EnKaizoku_Stunned(EnKaizoku* self, PlayState* play);                 // 0x2C6E60

#ifdef __cplusplus
}
#endif

#endif
