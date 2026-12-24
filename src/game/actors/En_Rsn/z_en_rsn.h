// The Bomb Shop's owner in the credits. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Rsn/z_en_rsn.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RSN_H
#define MM3D_Z_EN_RSN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRsn;

typedef void (*EnRsnActionFunc)(struct EnRsn*, PlayState*);

typedef struct EnRsn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ EnRsnActionFunc actionFunc;
    /* 0x2E0 */ char unk_2E0[0xC];
} EnRsn; // size = 0x2EC

void EnRsn_Update(Actor* thisx, PlayState* play); // 0x3A69F0

#ifdef __cplusplus
}
#endif

#endif
