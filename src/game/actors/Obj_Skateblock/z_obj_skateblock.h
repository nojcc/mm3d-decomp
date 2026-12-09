// A block that slides on ice when pushed. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Skateblock/z_obj_skateblock.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_SKATEBLOCK_H
#define MM3D_Z_OBJ_SKATEBLOCK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjSkateblock;

typedef void (*ObjSkateblockActionFunc)(struct ObjSkateblock*, PlayState*);

typedef struct ObjSkateblock {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjSkateblockActionFunc actionFunc;
    /* 0x210 */ char unk_210[0x4];
    /* 0x214 */ f32 unk_214; // mm's unk_164
    /* 0x218 */ char unk_218[0xA];
    /* 0x222 */ s16 unk_222[4]; // mm's unk_172
    /* 0x22A */ char unk_22A[0x46];
    /* 0x270 */ u8 unk_270;  // mm's unk_1C0: the block's bit in PlayState.unk_F058
    /* 0x271 */ u8 unk_271;  // mm's unk_1C1
    /* 0x274 */ void* model; // MM3D's: the block's model, freed by FUN_004aa130
} ObjSkateblock;

void FUN_004aa130(Actor* thisx, PlayState* play);                // 0x4AA130
void func_80A22308(ObjSkateblock* self);                         // 0x3119E8
void func_80A22334(ObjSkateblock* self, PlayState* play);        // 0x582DD8
void ObjSkateblock_Update(ObjSkateblock* self, PlayState* play); // 0x4CF3B4

#ifdef __cplusplus
}
#endif

#endif
