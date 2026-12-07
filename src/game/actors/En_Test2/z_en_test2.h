// The objects shown only through the Lens of Truth. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Test2/z_en_test2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TEST2_H
#define MM3D_Z_EN_TEST2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnTest2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ void* model; // MM3D's: FUN_004ee478's
} EnTest2;

#define ENTEST2_GET_TYPE(thisx) ((thisx)->params)

extern s16 sEnTest2ObjectIds[];   // 0x006855C4, mm's sObjectIds
extern s8 sEnTest2ModelIndices[]; // 0x00625298, MM3D's: the model index of each type

void EnTest2_Draw(Actor* thisx, PlayState* play);          // 0x403FA4
void EnTest2_UpdateForLens(Actor* thisx, PlayState* play); // 0x403FD8

#ifdef __cplusplus
}
#endif

#endif
