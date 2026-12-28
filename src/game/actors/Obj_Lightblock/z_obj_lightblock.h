// The light block. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Lightblock/z_obj_lightblock.h, as far as ObjLightblock_Wait reads it.
#ifndef MM3D_Z_OBJ_LIGHTBLOCK_H
#define MM3D_Z_OBJ_LIGHTBLOCK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjLightblock;

typedef void (*ObjLightblockActionFunc)(struct ObjLightblock*, PlayState*);

typedef struct ObjLightblock {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ void* model; // MM3D's
    /* 0x210 */ char unk_210[0x8];
    /* 0x218 */ ColliderCylinder collider;
    /* 0x270 */ ObjLightblockActionFunc actionFunc;
    /* 0x274 */ char unk_274[0x3];
    /* 0x277 */ s8 collisionCounter;
} ObjLightblock;

void ObjLightblock_Wait(ObjLightblock* self, PlayState* play);         // 0x582D48
void ObjLightblock_PlayCutscene(ObjLightblock* self, PlayState* play); // 0x340B3C
void FUN_004ceb78(Actor* thisx, PlayState* play);                      // 0x4CEB78, mm's ObjLightblock_Update

#ifdef __cplusplus
}
#endif

#endif
