// The Deku Nut's flash. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_M_Fire1/z_en_m_fire1.h; its fields at MM3D's offsets (Actor is 0x1F8 bytes).
#ifndef MM3D_Z_EN_M_FIRE1_H
#define MM3D_Z_EN_M_FIRE1_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnMFire1 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ f32 timer;
} EnMFire1; // size = 0x254

#ifdef __cplusplus
}
#endif

#endif
