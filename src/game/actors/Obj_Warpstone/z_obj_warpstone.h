// From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
// src/overlays/actors/ovl_Obj_Warpstone/z_obj_warpstone.h. The offsets are MM3D's, from FUN_004bfbfc; unk_267 is
// MM3D's own, as are bits 4 to 9 of params.
#ifndef MM3D_Z_OBJ_WARPSTONE_H
#define MM3D_Z_OBJ_WARPSTONE_H

#include "global.h"

#define OBJ_WARPSTONE_GET_200(thisx) (((thisx)->params >> 9) & 1)
#define OBJ_WARPSTONE_GET_OWL_WARP_ID(thisx) ((u16)((thisx)->params & 0xF))
#define OBJ_WARPSTONE_GET_1F0(thisx) (((thisx)->params & 0x1F0) >> 4)
#define GET_OWL_STATUE_ACTIVATED(owlId) (gCommonData.save.owlActivationFlags & gBitFlags[owlId])

struct ObjWarpstone;

typedef s32 (*ObjWarpstoneActionFunc)(struct ObjWarpstone* self, PlayState* play);

typedef struct ObjWarpstone {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ u8 isTalking;
    /* 0x265 */ u8 openingCSTimer;
    /* 0x266 */ u8 modelIndex;
    /* 0x267 */ u8 unk_267;
    /* 0x268 */ ObjWarpstoneActionFunc actionFunc;
    /* 0x26C */ struct Model* models[3]; // MM3D's, made by its Init
    /* 0x278 */ char unk_278[0x8];
    /* 0x280 */ CmabResource* anims[3]; // MM3D's: material animations 0 to 2 of the actor's object
    /* 0x28C */ u8 unk_28C;             // MM3D's: set when the opening cutscene starts the animations
} ObjWarpstone;                         // size = 0x290

extern "C" {

s32 ObjWarpstone_BeginOpeningCutscene(ObjWarpstone* self, PlayState* play); // 0x30E7B8
s32 FUN_00577bfc(ObjWarpstone* self, PlayState* play);                      // 0x577BFC
}

#endif
