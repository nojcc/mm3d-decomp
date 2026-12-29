// The beehive. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Comb/z_obj_comb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_COMB_H
#define MM3D_Z_OBJ_COMB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjComb;

typedef void (*ObjCombActionFunc)(struct ObjComb*, PlayState*);

#define OBJCOMB_GET_F(thisx) ((thisx)->params & 0xF)
#define OBJCOMB_GET_10(thisx) (((thisx)->params >> 4) & 0x1)
#define OBJCOMB_GET_1F(thisx) ((thisx)->params & 0x1F)
#define OBJCOMB_GET_3F(thisx) ((thisx)->params & 0x3F)
#define OBJCOMB_GET_80(thisx) (((thisx)->params >> 7) & 0x1)
#define OBJCOMB_GET_7F00(thisx) (((thisx)->params >> 0x8) & 0x7F)
#define OBJCOMB_GET_8000(thisx) (((thisx)->params >> 0xE) & 2)

typedef struct ObjComb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjCombActionFunc actionFunc;
    /* 0x1FC */ ColliderJntSph collider;
    /* 0x21C */ ColliderJntSphElement colliderElements[1];
    /* 0x26C */ s16 unk_1A8;
    /* 0x26E */ s16 unk_1AA;
    /* 0x270 */ s16 unk_1AC;
    /* 0x272 */ s16 unk_1AE;
    /* 0x274 */ s16 unk_1B0;
    /* 0x276 */ s8 unk_1B2;
    /* 0x277 */ s8 unk_1B3;
    /* 0x278 */ s8 unk_1B5;
    /* 0x279 */ s8 unk_1B6;
    /* 0x27A */ s8 unk_1B7;
    /* 0x27B */ s8 unk_1B8;
    /* 0x27C */ s16 unk_1B4; // mm's s8 at 0x1B4; MM3D's timer starts at 150 (mm's 100), past a s8
    /* 0x280 */ void* model; // MM3D's: func_003B9C2C(actor, play, 1, 1)
} ObjComb;                   // size = 0x284

struct ColliderJntSphInit;

extern InitChainEntry sObjCombInitChain[];           // 0x0068A2B8, mm's sInitChain
extern struct ColliderJntSphInit sObjCombJntSphInit; // 0x0068A2A8, mm's sJntSphInit

void func_8098D8C8(ObjComb* self, PlayState* play); // 0x3B6F10
void func_8098DA74(ObjComb* self, PlayState* play); // 0x2BE308
void func_8098DC60(ObjComb* self, PlayState* play); // 0x5278B8
void func_8098DEA0(ObjComb* self, PlayState* play); // 0x524BFC

#ifdef __cplusplus
}
#endif

#endif
