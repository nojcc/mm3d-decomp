// Epona and the other horses. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Horse/z_en_horse.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HORSE_H
#define MM3D_Z_EN_HORSE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnHorse_RandomOffset(Vec3f* src, f32 dist, Vec3f* dst);

#ifdef __cplusplus
}
#endif

#endif
