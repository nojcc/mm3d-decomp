// The fishing pond. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fishing/z_en_fishing.h, as far as func_809036BC reads it.
#ifndef MM3D_Z_EN_FISHING_H
#define MM3D_Z_EN_FISHING_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFishing;

typedef struct EnFishing {
    /* 0x000 */ Actor actor;
} EnFishing;

void EnFishing_SpawnDustSplash(Vec3f* projectedPos, void* effects, Vec3f* pos, Vec3f* velocity, f32 scale); // 0x24A2B8
void func_809036BC(EnFishing* self, PlayState* play);                                                       // 0x3B8900

#ifdef __cplusplus
}
#endif

#endif
