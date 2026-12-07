// A bug from a bottle. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Insect/z_en_insect.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_INSECT_H
#define MM3D_Z_EN_INSECT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnInsect;

typedef void (*EnInsectActionFunc)(struct EnInsect*, PlayState*);

#define INSECT_FLAG_IS_SHORT_LIVED (1 << 2)
#define INSECT_FLAG_CRAWLING (1 << 8)

typedef struct EnInsect {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x70];
    /* 0x268 */ SkelAnime skelAnime;
    /* 0x2F0 */ char unk_2F0[0x3AC];
    /* 0x69C */ EnInsectActionFunc actionFunc;
    /* 0x6A0 */ u16 insectFlags;
    /* 0x6A2 */ char unk_6A2[0x4];
    /* 0x6A6 */ s16 actionTimer;
} EnInsect;

void EnInsect_Draw(Actor* thisx, PlayState* play);       // 0x3FE42C
void EnInsect_SlowDown(EnInsect* self, PlayState* play); // 0x527720

#ifdef __cplusplus
}
#endif

#endif
