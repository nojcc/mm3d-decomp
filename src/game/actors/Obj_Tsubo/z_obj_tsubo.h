// Pots. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Tsubo/z_obj_tsubo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_TSUBO_H
#define MM3D_Z_OBJ_TSUBO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjTsubo;

#define OBJ_TSUBO_P001F(thisx) ((thisx)->params & 0x1F)
#define OBJ_TSUBO_ZROT(thisx) ((thisx)->home.rot.z)

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Sw/z_en_sw.h.
#define ENSW_GETS_3(params) ((params & 3) & 0xFF)
#define ENSW_GETS_3FC(params) ((params & 0xFC) >> 2) // mm reads 8 bits, MM3D 6

typedef void (*ObjTsuboActionFunc)(struct ObjTsubo*, PlayState*);

typedef struct ObjTsubo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjTsuboActionFunc actionFunc;
    /* 0x1FC */ ColliderCylinder cylinderCollider;
    /* 0x254 */ char unk_254[0x4];
    /* 0x258 */ s8 unk_258; // mm's unk_195
    /* 0x259 */ char unk_259[0x7];
    /* 0x260 */ void* model; // MM3D's
} ObjTsubo;

void ObjTsubo_Draw(Actor* thisx, PlayState* play);             // 0x4391FC
void func_809289E4(ObjTsubo* self, PlayState* play);           // 0x527D74
void func_80927818(ObjTsubo* self, PlayState* play, s32 arg2); // 0x347F0C

#ifdef __cplusplus
}
#endif

#endif
