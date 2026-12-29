// Pots. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Tsubo/z_obj_tsubo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_TSUBO_H
#define MM3D_Z_OBJ_TSUBO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjTsubo;

#define OBJ_TSUBO_ZROT(thisx) ((thisx)->home.rot.z)

typedef void (*ObjTsuboActionFunc)(struct ObjTsubo*, PlayState*);

typedef struct ObjTsubo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjTsuboActionFunc actionFunc;
    /* 0x1FC */ ColliderCylinder cylinderCollider;
    /* 0x254 */ char unk_254[0x4];
    /* 0x258 */ s8 unk_258; // mm's unk_195
    /* 0x259 */ s8 homeRoom;
    /* 0x25A */ s8 unk_25A; // mm's unk_197
    /* 0x25B */ s8 unk_25B; // mm's unk_198
    /* 0x25C */ s8 objectSlot;
    /* 0x25D */ s8 unk_25D; // mm's unk_19A
    /* 0x25E */ char unk_25E[0x2];
    /* 0x260 */ void* model;        // MM3D's
    /* 0x264 */ PlayState* unk_264; // MM3D's
} ObjTsubo;

#define OBJ_TSUBO_GET_TYPE(thisx) (((thisx)->params >> 7) & 3)

typedef struct ObjTsuboData {
    /* 0x00 */ s16 objectId;
    /* 0x04 */ f32 scale;
    /* 0x08 */ s32 modelIndex; // MM3D's: where mm has modelDL
    /* 0x0C */ s32 shardIndex; // and shardDL
    /* 0x10 */ s16 radius;
    /* 0x12 */ s16 height;
    /* 0x14 */ ObjTsuboActionFunc breakPot1;
    /* 0x18 */ ObjTsuboActionFunc breakPot2;
    /* 0x1C */ ObjTsuboActionFunc breakPot3;
} ObjTsuboData; // size = 0x20

void ObjTsubo_Init(Actor* thisx, PlayState* play);             // 0x3DBEF8
void FUN_0025fa7c(ObjTsubo* self, PlayState* play);            // 0x25FA7C, mm's func_80928928
void ObjTsubo_Draw(Actor* thisx, PlayState* play);             // 0x4391FC
void func_809289E4(ObjTsubo* self, PlayState* play);           // 0x527D74
void func_80927818(ObjTsubo* self, PlayState* play, s32 arg2); // 0x347F0C

void FUN_004e0888(ObjTsubo* self, PlayState* play); // 0x4E0888
void FUN_004fff70(ObjTsubo* self, PlayState* play); // 0x4FFF70
void FUN_004ef8d4(ObjTsubo* self, PlayState* play); // 0x4EF8D4
void FUN_004c6c98(ObjTsubo* self, PlayState* play); // 0x4C6C98
void FUN_004efb38(ObjTsubo* self, PlayState* play); // 0x4EFB38
void FUN_004e0a94(void);                            // 0x4E0A94, empty

static inline bool func_809275C0(ObjTsubo* self, PlayState* play) {
    s32 chestFlag = -1;
    s32 skulltulaParams = (OBJ_TSUBO_P001F(&self->actor) << 2) | 0xFF01;

    if (ENSW_GETS_3(skulltulaParams)) {
        chestFlag = ENSW_GETS_3FC(skulltulaParams);
    }

    return (chestFlag < 0) == true || !Flags_GetTreasure(play, chestFlag);
}

#ifdef __cplusplus
}
#endif

#endif
