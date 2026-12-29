// The Sun’s Song effect. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Oceff_Spot/z_oceff_spot.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OCEFF_SPOT_H
#define MM3D_Z_OCEFF_SPOT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct OceffSpot;

typedef void (*OceffSpotActionFunc)(struct OceffSpot*, PlayState*);

typedef struct OceffSpot {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ LightNode* lightNode1;
    /* 0x1FC */ LightInfo lightInfo1;
    /* 0x214 */ LightNode* lightNode2;
    /* 0x218 */ LightInfo lightInfo2;
    /* 0x230 */ f32 unk16C; // mm's unk16C
    /* 0x234 */ u16 timer;
    /* 0x238 */ OceffSpotActionFunc actionFunc;
} OceffSpot;

void OceffSpot_Destroy(Actor* thisx, PlayState* play); // 0x1EAA88
void OceffSpot_Wait(OceffSpot* self, PlayState* play); // 0x25F480
void OceffSpot_End(OceffSpot* self, PlayState* play);  // 0x25F5D4

void FUN_0044a7d4(PlayState* play, f32 intensity, f32 fogNear, f32 fogColor, f32 ambient); // 0x44A7D4

#ifdef __cplusplus
}
#endif

#endif
