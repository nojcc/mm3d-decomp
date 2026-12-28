// The Postman's letter to himself. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mm2/z_en_mm2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MM2_H
#define MM3D_Z_EN_MM2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMm2;

typedef void (*EnMm2ActionFunc)(struct EnMm2*, PlayState*);

typedef struct EnMm2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model;
    /* 0x1FC */ EnMm2ActionFunc actionFunc;
} EnMm2;

void FUN_0039ff0c(Actor* thisx, PlayState* play);     // 0x39FF0C, mm's EnMm2_Update
void EnMm2_WaitForRead(EnMm2* self, PlayState* play); // 0x588F40
void FUN_00324e48(Actor* thisx, PlayState* play);     // 0x324E48, mm's EnMm2_Destroy
void EnMm2_Reading(EnMm2* self, PlayState* play);     // 0x584CEC

#ifdef __cplusplus
}
#endif

#endif
