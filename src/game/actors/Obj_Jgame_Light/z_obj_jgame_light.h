// The torch of the fisherman's jumping game. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Jgame_Light/z_obj_jgame_light.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_JGAME_LIGHT_H
#define MM3D_Z_OBJ_JGAME_LIGHT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ModelPair;

typedef struct ObjJgameLight {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ char unk_250[0x4];
    /* 0x254 */ LightNode* lightNode;
    /* 0x258 */ char unk_258[0x2C];
    /* 0x284 */ void* unk_284;          // MM3D's: a model from another object's archive (FUN_00203a30)
    /* 0x288 */ void* unk_288;          // MM3D's: likewise
    /* 0x28C */ void* model;            // MM3D's: func_003B9C2C's
    /* 0x290 */ struct ModelPair* pair; // MM3D's
} ObjJgameLight;                        // size = 0x294

void ObjJgameLight_Destroy(Actor* thisx, PlayState* play); // 0x4BECEC

#ifdef __cplusplus
}
#endif

#endif
