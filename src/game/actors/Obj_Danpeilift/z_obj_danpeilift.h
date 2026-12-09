// The moving platforms of Deku Shrine and Ikana's graveyard. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Danpeilift/z_obj_danpeilift.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_DANPEILIFT_H
#define MM3D_Z_OBJ_DANPEILIFT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjDanpeilift;

typedef void (*ObjDanpeiliftActionFunc)(struct ObjDanpeilift*, PlayState*);

#define OBJDANPEILIFT_GET_TYPE(thisx) (((thisx)->params >> 0xF) & 1)
#define OBJDANPEILIFT_REACT_TO_PLAYER_ON_TOP(thisx) (((thisx)->params >> 0xE) & 1)
#define OBJDANPEILIFT_GET_STARTING_POINT(thisx) (((thisx)->params >> 7) & 0x1F)
#define OBJDANPEILIFT_GET_PATH_INDEX(thisx) ((thisx)->params & 0x7F)
#define OBJDANPEILIFT_SHOULD_TELEPORT(thisx) (((thisx)->params >> 0xC) & 1)
#define OBJDANPEILIFT_GET_SPEED(thisx) ((thisx)->home.rot.z * 0.1f)

typedef struct ObjDanpeilift {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjDanpeiliftActionFunc actionFunc;
    /* 0x210 */ f32 speed;
    /* 0x214 */ s32 endPoint;
    /* 0x218 */ s32 curPoint;
    /* 0x21C */ s32 direction;
    /* 0x220 */ Vec3s* pathPoints;
    /* 0x224 */ s32 isPlayerOnTop;
    /* 0x228 */ s32 isPlayerOnTopPrev;
    /* 0x22C */ f32 cycleSpeed;
    /* 0x230 */ f32 maxHeight;
    /* 0x234 */ s16 cycle;
    /* 0x236 */ s16 waitTimer;
    /* 0x238 */ s16 cutsceneTimer;
    /* 0x23A */ char unk_23A[0x2];
    /* 0x23C */ void* model; // MM3D's: the model func_003B9C2C makes
} ObjDanpeilift;

extern InitChainEntry sObjDanpeiliftInitChain[]; // 0x0068A2E8, mm's sInitChain

void ObjDanpeilift_Init(Actor* thisx, PlayState* play);  // 0x4A8380
void FUN_002d1d1c(ObjDanpeilift* self, PlayState* play); // mm's ObjDanpeilift_Teleport; byte-identical to FUN_002d1ccc
void ObjDanpeilift_Move(ObjDanpeilift* self, PlayState* play); // 0x58F850
void ObjDanpeilift_Wait(ObjDanpeilift* self, PlayState* play); // 0x2856CC
// mm's ObjDanpeilift_DoNothing: a bare `bx lr` in MM3D, of which the game has many.
void FUN_00284a58(ObjDanpeilift* self, PlayState* play); // 0x284A58

// mm's ObjDanpeilift_Update; the game has two copies of its code (0x4A9ED0, 0x4CE054).
void FUN_004a9ed0(Actor* thisx, PlayState* play); // 0x4A9ED0

#ifdef __cplusplus
}
#endif

#endif
