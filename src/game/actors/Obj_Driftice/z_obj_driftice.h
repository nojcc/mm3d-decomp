// Drifting ice platforms. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Driftice/z_obj_driftice.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_DRIFTICE_H
#define MM3D_Z_OBJ_DRIFTICE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjDriftice;

typedef void (*ObjDrifticeActionFunc)(struct ObjDriftice*, PlayState*);

typedef struct ObjDriftice {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjDrifticeActionFunc actionFunc;
    /* 0x210 */ char unk_210[0x10];
    /* 0x220 */ char unk_220[0xD4]; // mm's unk_170; func_80A66E30's first argument
    /* 0x2F4 */ s16 unk_244;        // mm's name
    /* 0x2F6 */ char unk_2F6[0x2];
    /* 0x2F8 */ s32 unk_248;   // mm's name
    /* 0x2FC */ s32 unk_2FC;   // mm's unk_24C
    /* 0x300 */ void* unk_300; // MM3D's: a model slot
} ObjDriftice;

#define OBJDRIFTICE_GET_ROT(thisx) ((thisx)->home.rot.x & 3)

void func_80A671CC(ObjDriftice* self);                  // 0x313D94
void func_80A671E0(ObjDriftice* self, PlayState* play); // 0x58F158
void func_80A66E30(char* arg0, ObjDriftice* self);      // 0x3E0FA0
void ObjDriftice_Update(Actor* thisx, PlayState* play); // 0x4A8510
void FUN_00464e40(Actor* thisx, PlayState* play);       // 0x464E40, mm's ObjDriftice_Destroy

#ifdef __cplusplus
}
#endif

#endif
