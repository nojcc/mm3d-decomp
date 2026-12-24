// Anju in her wedding dress. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_And/z_en_and.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_AND_H
#define MM3D_Z_EN_AND_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnAnd;

typedef void (*EnAndActionFunc)(struct EnAnd*, PlayState*);

typedef struct EnAnd {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xA10];
    /* 0xC94 */ EnAndActionFunc actionFunc;
    /* 0xC98 */ char unk_C98[0x3C];
    /* 0xCD4 */ s16 blinkTimer;
    /* 0xCD6 */ s16 eyeTexIndex;
    /* 0xCD8 */ char unk_CD8[0x14];
} EnAnd; // size = 0xCEC

void EnAnd_Update(Actor* thisx, PlayState* play); // 0x38F2D0

#ifdef __cplusplus
}
#endif

#endif
