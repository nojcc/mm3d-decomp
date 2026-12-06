// The Deku Butler. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dno/z_en_dno.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DNO_H
#define MM3D_Z_EN_DNO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDno;

typedef void (*EnDnoActionFunc)(struct EnDno*, PlayState*);

typedef struct EnDno {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnDnoActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0xC44];
    /* 0xE40 */ s32 getItemId;
} EnDno;

void func_80A72598(EnDno* self, PlayState* play); // 0x4AEC38

#ifdef __cplusplus
}
#endif

#endif
