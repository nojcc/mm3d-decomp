// The gravestone. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Hakaisi/z_obj_hakaisi.h, as far as func_80B14460 reads it.
#ifndef MM3D_Z_OBJ_HAKAISI_H
#define MM3D_Z_OBJ_HAKAISI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjHakaisi;

typedef void (*ObjHakaisiActionFunc)(struct ObjHakaisi*, PlayState*);

typedef struct ObjHakaisi {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjHakaisiActionFunc actionFunc;
    /* 0x210 */ char unk_210[0x36];
    /* 0x246 */ s16 csId;
    /* 0x248 */ s16 unk_248; // mm's unk_198
    /* 0x24A */ s16 unk_19A;
} ObjHakaisi;

void func_80B14460(ObjHakaisi* self, PlayState* play); // 0x36F57C
void func_80B14524(ObjHakaisi* self, PlayState* play); // 0x465734
void func_80B1456C(ObjHakaisi* self, PlayState* play); // 0x4A8CA0
void func_80B149C0(ObjHakaisi* self, PlayState* play); // 0x3B3178

#ifdef __cplusplus
}

// These take a vector by value, as mm's do; see Vec3fArg in include/functions.h.
void func_80B14A24(ObjHakaisi* self, PlayState* play, Vec3fArg vec);             // 0x4E55E0
void func_80B14B6C(ObjHakaisi* self, PlayState* play, Vec3fArg vec, s16 arg3);   // 0x4E54BC
void func_80B14CF8(PlayState* play, Vec3fArg vec, s16 arg2, s16 arg3, s32 arg4); // 0x43816C
#endif

#endif
