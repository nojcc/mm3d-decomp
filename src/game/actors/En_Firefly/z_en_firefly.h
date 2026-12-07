// The Keese. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Firefly/z_en_firefly.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FIREFLY_H
#define MM3D_Z_EN_FIREFLY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFirefly;

typedef void (*EnFireflyActionFunc)(struct EnFirefly*, PlayState*);

typedef struct EnFirefly {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4E4];
    /* 0x764 */ EnFireflyActionFunc actionFunc;
    /* 0x768 */ char unk_768[0x4];
    /* 0x76C */ s16 timer;
    /* 0x76E */ s16 pitchTarget;
} EnFirefly;

void EnFirefly_FlyAway(EnFirefly* self, PlayState* play); // 0x27B500

#ifdef __cplusplus
}
#endif

#endif
