// A Swamp Spider House or Oceanside Spider House man. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Sth/z_en_sth.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_STH_H
#define MM3D_Z_EN_STH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSth;

typedef void (*EnSthActionFunc)(struct EnSth*, PlayState*);

typedef struct EnSth {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2DC */ char unk_2DC[0x690];
    /* 0x96C */ EnSthActionFunc actionFunc;
} EnSth;

extern u16 sSthOceanspiderhousePanicText[]; // 0x00683CC4

void EnSth_HandlePanicConversation(EnSth* self, PlayState* play); // 0x3BEE88

#ifdef __cplusplus
}
#endif

#endif
