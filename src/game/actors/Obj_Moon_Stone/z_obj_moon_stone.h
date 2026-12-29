// The Moon's Tear. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Moon_Stone/z_obj_moon_stone.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_MOON_STONE_H
#define MM3D_Z_OBJ_MOON_STONE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjMoonStone;

typedef void (*ObjMoonStoneActionFunc)(struct ObjMoonStone*, PlayState*);

typedef struct ObjMoonStone {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ ObjMoonStoneActionFunc actionFunc;
    /* 0x254 */ char unk_254[0x4];
    /* 0x258 */ void* model1;
    /* 0x25C */ void* model2; // drawn facing the camera
    /* 0x260 */ void* model3;
} ObjMoonStone; // size = 0x264 (at least)

void func_80C0662C(ObjMoonStone* self);                  // 0x4FE3F0
void func_80C06640(ObjMoonStone* self, PlayState* play); // 0x4CF05C
void ObjMoonStone_Draw(Actor* thisx, PlayState* play);   // 0x4CEF9C
void func_80C06870(ObjMoonStone* self, PlayState* play); // 0x4E5EF4
void func_80C06768(ObjMoonStone* self, PlayState* play); // 0x4A9988
void FUN_004e7804(ObjMoonStone* self, PlayState* play);  // 0x4E7804, the action after func_80C06870's
void FUN_0046bedc(ObjMoonStone* self, PlayState* play);  // 0x46BEDC

#ifdef __cplusplus
}
#endif

#endif
