// Ikana Canyon cutscene effects (the light that clears the canyon's curse). From zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, src/overlays/actors/ovl_Demo_Syoten/z_demo_syoten.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DEMO_SYOTEN_H
#define MM3D_Z_DEMO_SYOTEN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DemoSyoten;

typedef void (*DemoSyotenActionFunc)(struct DemoSyoten*, PlayState*);

// MM3D's offsets.
typedef struct DemoSyoten {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ void* unk_1FC; // a model (FUN_001fe898, FUN_0020a898)
    /* 0x200 */ char unk_200[0x4];
    /* 0x204 */ u16 unk_3E4; // mm's names, after their offsets there
    /* 0x206 */ s16 unk_3E6;
    /* 0x208 */ char unk_208[0x8];
    /* 0x210 */ u16 cueType;
    /* 0x212 */ u16 cueId;
    /* 0x214 */ DemoSyotenActionFunc actionFunc;
} DemoSyoten;

#define NA_SE_IT_DM_FLYING_GOD_DASH 0x1000228 // MM3D's id

void DemoSyoten_Draw(Actor* thisx, PlayState* play);   // 0x474DF0
void func_80C16DD4(DemoSyoten* self, PlayState* play); // 0x518E14
void func_80C17690(Actor* thisx, PlayState* play);     // 0x498FF8
void func_80C17008(DemoSyoten* self, PlayState* play); // 0x519164
void FUN_00474ee0(Actor* thisx, PlayState* play);      // 0x474EE0, mm's DemoSyoten_Update

#ifdef __cplusplus
}
#endif

#endif
