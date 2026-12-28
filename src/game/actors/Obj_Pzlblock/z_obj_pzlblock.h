// The puzzle block. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Pzlblock/z_obj_pzlblock.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_PZLBLOCK_H
#define MM3D_Z_OBJ_PZLBLOCK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjPzlblock;

typedef void (*ObjPzlblockActionFunc)(struct ObjPzlblock*, PlayState*);

#define OBJPZLBLOCK_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define OBJPZLBLOCK_GET_700(thisx) (((thisx)->params >> 8) & 7)
#define OBJPZLBLOCK_GET_1000(thisx) (((thisx)->params >> 0xC) & 1)
#define OBJPZLBLOCK_GET_ROTZ(thisx) ((thisx)->home.rot.z & 7)

typedef struct ObjPzlblock {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjPzlblockActionFunc actionFunc;
    /* 0x210 */ s32 updBgCheckInfoFlags;
    /* 0x214 */ f32* unk_164;
    /* 0x218 */ f32 unk_168;
    /* 0x21C */ s16 unk_16C;
    /* 0x21E */ s16 unk_16E[4];
    /* 0x226 */ s16 unk_176;
    /* 0x228 */ s16 unk_178;
    /* 0x22A */ s8 objectSlot;
    /* 0x22C */ void* model; // MM3D's: func_003B9C2C's model of the block
} ObjPzlblock;               // size = 0x230

// mm's: the object, collision header and display list of each block type. MM3D's holds the collision header's
// index in the object (FUN_00334434) and the model's index (func_003B9C2C) in place of the two pointers.
typedef struct ObjPzlblockStruct {
    /* 0x0 */ s16 objectId;
    /* 0x4 */ s32 colHeaderIndex;
    /* 0x8 */ s32 modelIndex;
} ObjPzlblockStruct; // size = 0xC

void func_809A3A48(ObjPzlblock* self);                  // 0x311960
void func_809A3A74(ObjPzlblock* self, PlayState* play); // 0x58162C
void func_809A3E58(Actor* thisx, PlayState* play);      // 0x4A9DFC
void func_809A3F0C(Actor* thisx, PlayState* play);      // 0x4A9DBC
void ObjPzlblock_Update(Actor* thisx, PlayState* play); // 0x502F40
void FUN_00466ff0(Actor* thisx, PlayState* play);       // 0x466FF0, mm's ObjPzlblock_Destroy

#ifdef __cplusplus
}
#endif

#endif
