// Rubble from Eyegore's attacks. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Estone/z_en_estone.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ESTONE_H
#define MM3D_Z_EN_ESTONE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnEstone;

typedef void (*EnEstoneActionFunc)(struct EnEstone*, PlayState*);

// MM3D's offsets.
typedef struct EnEstone {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnEstoneActionFunc actionFunc;
    /* 0x1FC */ f32 scale;
    /* 0x200 */ Vec3f rot;
    /* 0x20C */ Vec3f rotVel;
    /* 0x218 */ s16 timer;
} EnEstone;

void FUN_0024c908(EnEstone* self, PlayState* play); // 0x24C908, mm's EnEstone_Inactive

#ifdef __cplusplus
}
#endif

#endif
