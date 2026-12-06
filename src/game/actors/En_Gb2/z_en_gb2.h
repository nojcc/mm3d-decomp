// The Ghost Hut’s keeper. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gb2/z_en_gb2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GB2_H
#define MM3D_Z_EN_GB2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGb2;

typedef void (*EnGb2ActionFunc)(struct EnGb2*, PlayState*);

typedef struct EnGb2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x284];
    /* 0x47C */ EnGb2ActionFunc actionFunc;
    /* 0x480 */ char unk_480[0x858];
    /* 0xCD8 */ u16 textId;
} EnGb2;

void func_80B10634(EnGb2* self, PlayState* play); // 0x29ADF0

#ifdef __cplusplus
}
#endif

#endif
