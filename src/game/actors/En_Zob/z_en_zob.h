// Japas, the Zora bassist. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Zob/z_en_zob.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZOB_H
#define MM3D_Z_EN_ZOB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnZob;

typedef void (*EnZobActionFunc)(struct EnZob*, PlayState*);

typedef struct EnZob {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x990];
    /* 0xB88 */ EnZobActionFunc actionFunc;
} EnZob;

void func_80BA00BC(EnZob* self, PlayState* play); // 0x25A764

#ifdef __cplusplus
}
#endif

#endif
