// A demo object. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Demo/z_obj_demo.h, as far as the C reads it.
#ifndef MM3D_Z_OBJ_DEMO_H
#define MM3D_Z_OBJ_DEMO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjDemo;

typedef void (*ObjDemoActionFunc)(struct ObjDemo*, PlayState*);

#define OBJDEMO_GET_SWITCH_FLAG_MASK(thisx) ((thisx)->params & 0xFF)
#define OBJDEMO_GET_SWITCH_FLAG(thisx) ((thisx)->params)

// MM3D's NA_BGM_IKANA_CASTLE with SEQ_FLAG_ASYNC, as the game plays it and checks for it.
#define NA_BGM_IKANA_CASTLE 0x100006F
#define SEQ_PLAYER_BGM_MAIN 0

typedef struct ObjDemo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjDemoActionFunc actionFunc;
    /* 0x1FC */ s32 unk_148;
    /* 0x200 */ f32 xzRange;
    /* 0x204 */ f32 yRange;
} ObjDemo;

void ObjDemo_Init(Actor* thisx, PlayState* play);          // 0x3B2A94
void ObjDemo_Update(Actor* thisx, PlayState* play);        // 0x408CD0
void func_80983678(struct ObjDemo* self, PlayState* play); // 0x56D024
void func_80983704(struct ObjDemo* self, PlayState* play); // 0x3E6890
s32 FUN_0018eab8(s32 seqPlayerIndex); // 0x18EAB8: mm's AudioSeq_GetActiveSeqId (unsorted/seq_player_mgr_wrappers.cpp)

#ifdef __cplusplus
}
#endif

#endif
