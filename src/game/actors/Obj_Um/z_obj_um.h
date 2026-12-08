// Cremia's cart. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Um/z_obj_um.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_UM_H
#define MM3D_Z_OBJ_UM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHorse;

typedef struct ObjUm {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0xC18];
    /* 0xE24 */ Actor* donkey; // mm's EnHorse*
    /* 0xE28 */ s32 pathIndex;
    /* 0xE2C */ s32 pointIndex;
    /* 0xE30 */ char unk_E30[0x30];
    /* 0xE60 */ s32 flags;
    /* 0xE64 */ char unk_E64[0xC];
    /* 0xE70 */ s32 animIndex;
} ObjUm;

typedef enum ObjUmPathState {
    /* 0 */ OBJUM_PATH_STATE_0,
    /* 1 */ OBJUM_PATH_STATE_1,
    /* 2 */ OBJUM_PATH_STATE_FINISH,
    /* 3 */ OBJUM_PATH_STATE_3,
    /* 4 */ OBJUM_PATH_STATE_4
} ObjUmPathState;

#define OBJ_UM_ANIM_TROT 0
#define OBJ_UM_ANIM_GALLOP 1
#define OBJ_UM_ANIM_IDLE 2

#define OBJ_UM_FLAG_0004 (1 << 2)
#define OBJ_UM_FLAG_0010 (1 << 4)

ObjUmPathState ObjUm_UpdatePath(ObjUm* self, PlayState* play); // 0x3895EC

#ifdef __cplusplus
}
#endif

#endif
