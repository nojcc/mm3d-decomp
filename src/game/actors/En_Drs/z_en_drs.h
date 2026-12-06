// The wedding dress mannequin. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Drs/z_en_drs.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DRS_H
#define MM3D_Z_EN_DRS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDrs;

typedef void (*EnDrsActionFunc)(struct EnDrs*, PlayState*);

typedef struct EnDrs {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1C8];
    /* 0x3C0 */ EnDrsActionFunc actionFunc;
    /* 0x3C4 */ char unk_3C4[0x58];
    /* 0x41C */ s8 moonMaskObjectSlot;
} EnDrs;

void EnDrs_Setup(EnDrs* self, PlayState* play); // 0x52D05C

#ifdef __cplusplus
}
#endif

#endif
