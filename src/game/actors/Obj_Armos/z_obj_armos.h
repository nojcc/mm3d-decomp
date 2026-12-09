// The Armos statue. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Armos/z_obj_armos.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_ARMOS_H
#define MM3D_Z_OBJ_ARMOS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjArmos;

typedef void (*ObjArmosActionFunc)(struct ObjArmos*, PlayState*);

#define OBJECT_AM_LIMB_MAX 5

#define OBJECT_AM_ANIM_PUSHED_BACK ((AnimationHeader*)1) // mm's gArmosPushedBackAnim, an index
#define GAMEPLAY_KEEP 1                                  // the object id

#define OBJARMOS_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define OBJARMOS_GET_ROTZ_7(thisx) ((thisx)->home.rot.z & 7)
#define OBJARMOS_GET_ROTX_F(thisx) ((thisx)->home.rot.x & 0xF)

typedef enum {
    /* 0 */ OBJARMOS_ROT_7_0,
    /* 1 */ OBJARMOS_ROT_7_1,
    /* 2 */ OBJARMOS_ROT_7_2,
    /* 3 */ OBJARMOS_ROT_7_3
} ObjArmosRot7;

typedef struct ObjArmos {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ SkelAnime skelAnime;
    /* 0x294 */ char unk_294[0x4];
    /* 0x298 */ SkelJoint jointTable[OBJECT_AM_LIMB_MAX];
    /* 0x39C */ SkelJoint morphTable[OBJECT_AM_LIMB_MAX];
    /* 0x4A0 */ void* model; // MM3D's: FUN_00203a30's, gameplay_keep's model 106
    /* 0x4A4 */ ObjArmosActionFunc actionFunc;
    /* 0x4A8 */ u32 updBgCheckInfoFlags;
    /* 0x4AC */ Vec3f unk_250;
    /* 0x4B8 */ f32* unk_25C;
    /* 0x4BC */ f32 unk_260;
    /* 0x4C0 */ s16 unk_264;
    /* 0x4C2 */ s16 unk_266[4];
} ObjArmos;

extern InitChainEntry sObjArmosInitChain[]; // 0x00689E28, mm's sInitChain

void func_809A54E0(ObjArmos* self, PlayState* play); // 0x580CC8
void func_809A57F4(ObjArmos* self, PlayState* play); // 0x2849CC

#ifdef __cplusplus
}
#endif

#endif
