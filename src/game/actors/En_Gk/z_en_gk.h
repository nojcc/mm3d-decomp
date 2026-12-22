// The Goron Elder's son. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gk/z_en_gk.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GK_H
#define MM3D_Z_EN_GK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGk;

typedef void (*EnGkActionFunc)(struct EnGk*, PlayState*);

typedef struct EnGk {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2DC];
    /* 0x4D4 */ EnGkActionFunc actionFunc;
    /* 0x4D8 */ char unk_4D8[0xC];
    /* 0x4E4 */ u16 unk_4E4;
    /* 0x4E6 */ char unk_4E6[0x7FE];
    /* 0xCE4 */ u16 unk_31C;
} EnGk;

void func_80B52430(EnGk* self, PlayState* play); // 0x3FAD2C
void func_80B525E0(EnGk* self, PlayState* play); // 0x32226C
void FUN_002dec84(EnGk* self, PlayState* play);
void FUN_00359648(EnGk* self, PlayState* play);
void FUN_0039a838(EnGk* self, PlayState* play);

#ifdef __cplusplus
}
#endif

#endif
