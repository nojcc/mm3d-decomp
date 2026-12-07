// Takkuri, the bird that steals items. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Thiefbird/z_en_thiefbird.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_THIEFBIRD_H
#define MM3D_Z_EN_THIEFBIRD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define EN_THIEFBIRD_BODYPART_9 9
#define EN_THIEFBIRD_BODYPART_MAX 11

typedef struct EnThiefbird {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x6AC];
    /* 0x92C */ s16 unk_190;
    /* 0x92E */ char unk_92E[0x2];
    /* 0x930 */ s16 unk_194;
    /* 0x932 */ s16 unk_196[6];
    /* 0x93E */ char unk_93E[0x112];
    /* 0xA50 */ Vec3f bodyPartsPos[EN_THIEFBIRD_BODYPART_MAX];
    /* 0xAD4 */ char unk_AD4[0x10];
    /* 0xAE4 */ struct EnItem00* unk_3EC; // mm's name, after its offset there
} EnThiefbird;

void func_80C11338(EnThiefbird* self, PlayState* play); // 0x4D41E0
void func_80C11538(EnThiefbird* self);                  // 0x2C3118

#ifdef __cplusplus
}
#endif

#endif
