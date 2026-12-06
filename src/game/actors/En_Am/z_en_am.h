// The Armos. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Am/z_en_am.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_AM_H
#define MM3D_Z_EN_AM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnAm {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x532];
    /* 0x72A */ s16 explodeTimer;
    /* 0x72C */ char unk_72C[0x4];
    /* 0x730 */ s16 armosYaw;
} EnAm;

void func_808B0208(EnAm* self, PlayState* play); // 0x2BD6C0
void func_808AFF9C(EnAm* self);                  // 0x30B324
void func_808B0358(EnAm* self);                  // 0x30CB94

#ifdef __cplusplus
}
#endif

#endif
