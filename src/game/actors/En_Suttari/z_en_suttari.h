// The Sakon's Hideout thief in town. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Suttari/z_en_suttari.h, as far as it is used.
#ifndef MM3D_Z_EN_SUTTARI_H
#define MM3D_Z_EN_SUTTARI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSuttari;

typedef void (*EnSuttariActionFunc)(struct EnSuttari*, PlayState*);

typedef struct EnSuttari {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ EnSuttariActionFunc actionFunc;
    /* 0x200 */ char unk_200[0x76C];
    /* 0x96C */ u16 flags1;
    /* 0x96E */ u16 flags2;
    /* 0x970 */ u16 textId;
    /* 0x972 */ char unk_972[0x1AC];
    /* 0xB1E */ s16 csIdList[2];
    /* 0xB22 */ s16 csIdIndex;
} EnSuttari;

void func_80BAAB78(EnSuttari* self, PlayState* play); // 0x4198F8
void func_80BADD0C(EnSuttari* self, PlayState* play); // 0x3EE34C

#ifdef __cplusplus
}
#endif

#endif
