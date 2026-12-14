// A flame wall. From zeldaret/oot3d (CC0-1.0), src/game/actors/Bg_Hidan_Firewall/z_bg_hidan_firewall.hpp,
// at MM3D's offsets: the actor is 0x1F8, so the cylinder follows it, and the model is 4 bytes after the cylinder.
#ifndef MM3D_Z_BG_HIDAN_FIREWALL_H
#define MM3D_Z_BG_HIDAN_FIREWALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BgHidanFirewall {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ char unk_250[0x4];
    /* 0x254 */ void* skelAnimModel;
} BgHidanFirewall;

void FUN_003262d8(Actor* thisx, PlayState* play); // 0x3262D8 oot3d's BgHidanFirewall_Destroy
void FUN_003d56a4(Actor* thisx, PlayState* play); // 0x3D56A4 the same body

#ifdef __cplusplus
}
#endif

#endif
