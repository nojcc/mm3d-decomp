// The Wilted Deku Baba. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Karebaba/z_en_karebaba.h, as far as it is used. MM3D has no joint tables before
// drawDmgEffType.
#ifndef MM3D_Z_EN_KAREBABA_H
#define MM3D_Z_EN_KAREBABA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnKarebaba;

typedef void (*EnKarebabaActionFunc)(struct EnKarebaba*, PlayState*);

#define KAREBABA_BODYPART_MAX 4

typedef struct EnKarebaba {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x150];
    /* 0x3D0 */ EnKarebabaActionFunc actionFunc;
    /* 0x3D4 */ u8 drawDmgEffType;
    /* 0x3D6 */ s16 timer;
    /* 0x3D8 */ f32 drawDmgEffAlpha;
    /* 0x3DC */ char unk_3DC[0x8];
    /* 0x3E4 */ Vec3f bodyPartsPos[KAREBABA_BODYPART_MAX];
    /* 0x414 */ char unk_414[0x4];
    /* 0x418 */ ColliderCylinder attackCollider;
    /* 0x470 */ ColliderCylinder hurtCollider;
} EnKarebaba;

extern struct AnimationHeader* gDekuBabaFastChompAnim; // 0x0067BCC0, a handle

void EnKarebaba_Dead(EnKarebaba* self, PlayState* play);         // 0x3BCF28
void EnKarebaba_DeadItemDrop(EnKarebaba* self, PlayState* play); // 0x335ED0
void EnKarebaba_Regrow(EnKarebaba* self, PlayState* play);       // 0x2A8170
void EnKarebaba_SetupIdle(EnKarebaba* self);                     // 0x30C2A0

#define ENKAREBABA_1 1
#define KAREBABA_MINI 2

#ifdef __cplusplus
}
#endif

#endif
