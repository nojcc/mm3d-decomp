// The spring water a bottle can be filled from. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Test5/z_en_test5.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TEST5_H
#define MM3D_Z_EN_TEST5_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTest5;

typedef void (*EnTest5ActionFunc)(struct EnTest5*, PlayState*);

typedef struct EnTest5 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Vec3f minPos;
    /* 0x204 */ f32 xLength;
    /* 0x208 */ f32 zLength;
    /* 0x20C */ EnTest5ActionFunc actionFunc;
} EnTest5;

#define ENTEST5_IS_HOT_SPRING(thisx) ((thisx)->params != 0)

void EnTest5_HandleBottleAction(EnTest5* self, PlayState* play); // 0x58B47C
void EnTest5_Update(EnTest5* self, PlayState* play);             // 0x4047C4

#ifdef __cplusplus
}
#endif

#endif
