// The spiked roller actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Spinyroll/z_obj_spinyroll.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_SPINYROLL_H
#define MM3D_Z_OBJ_SPINYROLL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjSpinyroll;

typedef void (*ObjSpinyrollActionFunc)(struct ObjSpinyroll*, PlayState*);

// mm's fields from 0x15C on, each 0xC0 further on: the DynaPolyActor is 0xB0 longer and the block at unk_454
// (mm's ObjSpinyrollStruct, 0xF8 bytes) is 0x108.
typedef struct {
    /* 0x0 */ f32 unk_00;
    /* 0x4 */ CollisionPoly* unk_04;
    /* 0x8 */ s32 bgId;
} ObjSpinyrollSubStruct; // size = 0xC

typedef struct ObjSpinyroll {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderTris collider;
    /* 0x22C */ ColliderTrisElement colliderElements[6];
    /* 0x454 */ char unk_454[0x100];
    /* 0x554 */ ObjSpinyrollSubStruct* unk_554; // mm's unk_3A4.unk_F0
    /* 0x558 */ char unk_558[0x4];
    /* 0x55C */ s32 unk_49C;
    /* 0x560 */ ObjSpinyrollActionFunc actionFunc;
    /* 0x564 */ f32 unk_4A4;
    /* 0x568 */ s32 unk_4A8;
    /* 0x56C */ Vec3f unk_4AC[2];
    /* 0x584 */ Vec3f unk_4C4;
    /* 0x590 */ f32 unk_4D0;
    /* 0x594 */ f32 unk_4D4;
    /* 0x598 */ s16 unk_4D8;
    /* 0x59A */ s16 unk_4DA;
    /* 0x59C */ s16 unk_4DC;
    /* 0x59E */ s16 unk_4DE;
    /* 0x5A0 */ s16 unk_4E0;
    /* 0x5A2 */ s16 unk_4E2;
} ObjSpinyroll; // size = 0x5A4

void func_80A1EAE0(ObjSpinyroll* self, PlayState* play); // 0x2D10C0
void FUN_0058f5f0(ObjSpinyroll* self, PlayState* play);  // 0x58F5F0
void FUN_0028867c(ObjSpinyroll* self, PlayState* play);  // 0x28867C

void func_80A1DE84(ObjSpinyroll* self);
s32 FUN_004711bc(ObjSpinyroll* self, PlayState* play, s32 arg2); // 0x4711BC
void FUN_002869a8(ObjSpinyroll* self, PlayState* play);          // 0x2869A8
void FUN_003c13d8(ObjSpinyroll* self, PlayState* play);          // 0x3C13D8

extern s16 D_80A1F1E4[]; // 0x0068C528
extern s16 D_80A1F20C[]; // 0x0068C4D0

#ifdef __cplusplus
}
#endif

#endif
