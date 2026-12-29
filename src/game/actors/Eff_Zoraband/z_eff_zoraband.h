// The light around Mikau's ghost and the Zora band's instruments. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Eff_Zoraband/z_eff_zoraband.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EFF_ZORABAND_H
#define MM3D_Z_EFF_ZORABAND_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EffZoraband {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s16 alpha;
    /* 0x1FA */ u16 stateFlags;
    /* 0x1FC */ char unk_1FC[0x4];     // mm's actionFunc, not read here
    /* 0x200 */ struct Model* unk_200; // EffZoraband_Draw draws it at the alpha
    /* 0x204 */ struct Model* unk_204;
} EffZoraband;

#define EFFZORABAND_GET_F(thisx) ((thisx)->params & 0xF)

#define NA_SE_EV_UFO_LIGHT_BEAM 0x10003FE // SFX_FLAG folded in

void EffZoraband_Draw(Actor* thisx, PlayState* play); // 0x49965C

#ifdef __cplusplus
}
#endif

#endif
