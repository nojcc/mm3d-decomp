// Treasure-chest light. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Demo_Tre_Lgt/z_demo_tre_lgt.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DEMO_TRE_LGT_H
#define MM3D_Z_DEMO_TRE_LGT_H

#include "global.h"
#include "grezzo/class_0063a3b8.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
    /* 0xC */ f32 unkC;
} DemoTreLgtInfo; // size = 0x10

struct DemoTreLgt;

typedef void (*DemoTreLgtActionFunc)(struct DemoTreLgt*, PlayState*);

typedef struct DemoTreLgt {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk63A3B8 skelAnime;
    /* 0x258 */ char unk_258[0x8E8];
    /* 0xB40 */ s32 action;
    /* 0xB44 */ u32 colorAlpha1;
    /* 0xB48 */ u32 colorAlpha2;
    /* 0xB4C */ u8 status;
    /* 0xB4D */ char unk_B4D[0x3];
    /* 0xB50 */ s32 animationType;
} DemoTreLgt;

// mm's D_808E1490, the two animation rows.
extern DemoTreLgtInfo D_808E1490[];
// mm's sAnimations: MM3D's are animation indices, {4, 3}.
extern s32 D_00668BFC[];
// mm's sActionFuncs, at 0x668C04.
extern DemoTreLgtActionFunc sDemoTreLgtActionFuncs[];

void DemoTreLgt_Wait(DemoTreLgt* self, PlayState* play);    // 0x38C6E8
void DemoTreLgt_Animate(DemoTreLgt* self, PlayState* play); // 0x38C5BC
void FUN_004990f4(Actor* thisx, PlayState* play);           // 0x4990F4, mm's DemoTreLgt_Update

#ifdef __cplusplus
}
#endif

#endif
