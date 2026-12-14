// Cutscene weather effects. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Demo_Kankyo/z_demo_kankyo.h, as far as the giants' object check reads it.
#ifndef MM3D_Z_DEMO_KANKYO_H
#define MM3D_Z_DEMO_KANKYO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DemoKankyo;

typedef void (*DemoKankyoActionFunc)(struct DemoKankyo*, PlayState*);

typedef struct DemoKankyo {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0x1500];
    /* 0x16F8 */ DemoKankyoActionFunc actionFunc;
    /* 0x16FC */ s32 objectSlot;
    /* 0x1700 */ u8 isSafeToDrawGiants;
} DemoKankyo;

void DemoKakyo_GiantObjectCheck(DemoKankyo* self, PlayState* play); // 0x58C2A0
void FUN_004f8e8c(DemoKankyo* self, PlayState* play);               // 0x4F8E8C
void FUN_00530784(DemoKankyo* self, PlayState* play);               // 0x530784

#ifdef __cplusplus
}
#endif

#endif
