// The flagpoles of Clock Town and the Great Bay coast. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hata/z_en_hata.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HATA_H
#define MM3D_Z_EN_HATA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnHata {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ SkelAnime skelAnime;
    /* 0x294 */ char unk_294[0x824]; // the rest of skelAnime and the joint tables
    /* 0xAB8 */ s16 unk_29C;
    /* 0xABA */ char pad_29E[0x2];
    /* 0xABC */ s16 unk_2A0;
    /* 0xAC0 */ Vec3f unk_2A4;
} EnHata;

void EnHata_Update(Actor* thisx, PlayState* play2); // 0x3CF0D4

#ifdef __cplusplus
}
#endif

#endif
