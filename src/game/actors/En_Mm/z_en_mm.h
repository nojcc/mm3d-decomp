// The Rock Sirloin. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Mm/z_en_mm.h, as far as
// EnMm_Init reads it.
#ifndef MM3D_Z_EN_MM_H
#define MM3D_Z_EN_MM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMm;

typedef void (*EnMmActionFunc)(struct EnMm*, PlayState*);

typedef struct EnMm {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ char unk_250[0x4];
    /* 0x254 */ EnMmActionFunc actionFunc;
    /* 0x258 */ void* model; // MM3D's: func_003B9C2C's model
} EnMm;

extern InitChainEntry sEnMmInitChain[];        // 0x0067D520, mm's sInitChain
extern ColliderCylinderInit sEnMmCylinderInit; // 0x0067D528, mm's sCylinderInit

void func_8096611C(EnMm* self, PlayState* play); // 0x2576E4
void func_80965D3C(EnMm* self, PlayState* play); // 0x340488
void func_80965DB4(EnMm* self, PlayState* play); // 0x587610
void EnMm_Init(Actor* thisx, PlayState* play);   // 0x2E4E3C
void EnMm_Update(Actor* thisx, PlayState* play); // 0x362D9C

static inline void EnMm_SetupAction(EnMm* self, EnMmActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

#ifdef __cplusplus
}
#endif

#endif
