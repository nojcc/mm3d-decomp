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

struct EnThiefbird;

typedef void (*EnThiefbirdActionFunc)(struct EnThiefbird*, PlayState*);

typedef struct EnThiefbird {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x6A4];
    /* 0x924 */ EnThiefbirdActionFunc actionFunc;
    /* 0x928 */ char unk_928[0x4];
    /* 0x92C */ s16 unk_190;
    /* 0x92E */ s16 unk_192;
    /* 0x930 */ s16 unk_194;
    /* 0x932 */ s16 unk_196[6];
    /* 0x93E */ char unk_93E[0x2];
    /* 0x940 */ ColliderJntSph collider;
    /* 0x960 */ ColliderJntSphElement colliderElements[3];
    /* 0xA50 */ Vec3f bodyPartsPos[EN_THIEFBIRD_BODYPART_MAX];
    /* 0xAD4 */ char unk_AD4[0xC];
    /* 0xAE0 */ f32 unk_3E0;
    /* 0xAE4 */ struct EnItem00* unk_3EC; // mm's name, after its offset there
} EnThiefbird;

void func_80C11338(EnThiefbird* self, PlayState* play); // 0x4D41E0
void func_80C11538(EnThiefbird* self);                  // 0x2C3118
void func_80C126D8(EnThiefbird* self, PlayState* play); // 0x2FA344

extern Vec3f D_80C13920; // 0x0079B9CC, mm's file static (the point the bird flies off to)

#ifdef __cplusplus
}
#endif

#endif
