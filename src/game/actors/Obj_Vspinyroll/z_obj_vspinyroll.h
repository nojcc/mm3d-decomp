// A spiked log that rolls up and down a wall. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Vspinyroll/z_obj_vspinyroll.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_VSPINYROLL_H
#define MM3D_Z_OBJ_VSPINYROLL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjVspinyroll;

typedef void (*ObjVspinyrollActionFunc)(struct ObjVspinyroll*, PlayState*);

#define OBJVSPINYROLL_GET_1C00(thisx) (((thisx)->params >> 0xA) & 7)

typedef struct {
    /* 0x00 */ Vec3f unk_00;
    /* 0x0C */ CollisionPoly* collisionPoly;
    /* 0x10 */ s32 bgId;
} ObjVspinyrollStruct2; // size = 0x14

typedef struct {
    /* 0x000 */ ObjVspinyrollStruct2 unk_000[24];
    /* 0x1E0 */ ObjVspinyrollStruct2* unk_1E0;
    /* 0x1E4 */ s32 unk_1E4;
} ObjVspinyrollStruct3; // size = 0x1E8

typedef struct ObjVspinyroll {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ ObjVspinyrollStruct3 unk_1A8; // mm's names, after their offsets there
    /* 0x44C */ ObjVspinyrollActionFunc actionFunc;
    /* 0x450 */ f32 unk_394;      // mm's name, after its offset there
    /* 0x454 */ s32 unk_398;      // mm's name, after its offset there
    /* 0x458 */ Vec3f unk_39C[2]; // likewise
    /* 0x470 */ Vec3f unk_3B4;    // likewise
    /* 0x47C */ s16 unk_3C0;      // likewise below
    /* 0x47E */ s16 unk_3C2;
    /* 0x480 */ s16 unk_3C4;
    /* 0x482 */ s16 unk_3C6;
    /* 0x484 */ s16 unk_3C8;
} ObjVspinyroll;

extern s16 D_80A3D4DC[]; // 0x0068CE18
extern s16 D_80A3D478[]; // 0x0068CE4C

s32 func_80A3CB94(ObjVspinyroll* self, PlayState* play, s32 arg2); // 0x49491C
void func_80A3C6CC(ObjVspinyroll* self);                           // 0x494840
void func_80A3CF4C(ObjVspinyroll* self, PlayState* play);          // 0x3C142C
void FUN_003eb8bc(ObjVspinyroll* self);                            // 0x3EB8BC mm's func_80A3CFAC
void FUN_0058345c(ObjVspinyroll* self, PlayState* play);           // 0x58345C mm's func_80A3CEE0
void func_80A3CFE0(ObjVspinyroll* self, PlayState* play);          // 0x2D110C
void func_80A3D0FC(ObjVspinyroll* self, PlayState* play);          // 0x286A8C
void func_80A3D038(ObjVspinyroll* self, PlayState* play);          // 0x590068

#ifdef __cplusplus
}
#endif

#endif
