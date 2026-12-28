// The Goron Elder's drum. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Jg_Gakki/z_obj_jg_gakki.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_JG_GAKKI_H
#define MM3D_Z_OBJ_JG_GAKKI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjJgGakki {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ ColliderCylinder collider;
} ObjJgGakki;

// MM3D's index of mm's gGoronElderDrumTakeOutAnim.
#define OBJ_JG_GAKKI_ANIM_TAKE_OUT ((struct AnimationHeader*)15)

void ObjJgGakki_Init(Actor* thisx, PlayState* play); // 0x466260
void FUN_004a9428(Actor* thisx, PlayState* play);    // 0x4A9428, mm's ObjJgGakki_Update
void FUN_004663f8(Actor* thisx, PlayState* play);    // 0x4663F8, mm's ObjJgGakki_Destroy

#ifdef __cplusplus
}
#endif

#endif
