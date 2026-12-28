// The grotto salesman. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hs2/z_en_hs2.h, as far as the init reads it. The action is at 0x854.
#ifndef MM3D_Z_EN_HS2_H
#define MM3D_Z_EN_HS2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHs2;

typedef void (*EnHs2ActionFunc)(struct EnHs2*, PlayState*);

typedef struct EnHs2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x65C];
    /* 0x854 */ EnHs2ActionFunc actionFunc;
} EnHs2;

void FUN_002dfbe8(Actor* thisx, PlayState* play);   // 0x2DFBE8 mm's EnHs2_Init
void FUN_0035e2e8(Actor* thisx, PlayState* play);   // 0x35E2E8 mm's EnHs2_Update
void EnHs2_DoNothing(EnHs2* self, PlayState* play); // 0x5872B4

#ifdef __cplusplus
}
#endif

#endif
