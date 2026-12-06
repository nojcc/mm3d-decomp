// Evan, the Indigo-Go's keyboardist. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Zos/z_en_zos.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZOS_H
#define MM3D_Z_EN_ZOS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnZos;

typedef void (*EnZosActionFunc)(struct EnZos*, PlayState*);

typedef struct EnZos {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x9D8];
    /* 0xBD0 */ EnZosActionFunc actionFunc;
} EnZos;

void func_80BBB8AC(EnZos* self, PlayState* play); // 0x282384

#ifdef __cplusplus
}
#endif

#endif
