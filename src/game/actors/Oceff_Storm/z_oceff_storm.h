// The Song of Storms' effect. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Oceff_Storm/z_oceff_storm.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OCEFF_STORM_H
#define MM3D_Z_OCEFF_STORM_H

#include "global.h"
#include "grezzo/class_0063c740.h"
#include "unk_79cec0.h"

#ifdef __cplusplus
extern "C" {
#endif

struct OceffStorm;

typedef void (*OceffStormActionFunc)(struct OceffStorm*, PlayState*);

typedef struct OceffStorm {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u16 counter;
    /* 0x1FA */ u8 primColorAlpha;
    /* 0x1FB */ u8 vtxAlpha;
    /* 0x1FC */ char unk_1FC[0x8];
    /* 0x204 */ OceffStormActionFunc actionFunc;
    /* 0x208 */ void* model;
    /* 0x20C */ Camera* unk_20C; // the camera that was active at init
    /* 0x210 */ void* unk_210;   // given back with FUN_001b6574
    /* 0x214 */ Unk79CEC0* unk_214;
    /* 0x218 */ Unk1F202C* unk_218;
    /* 0x21C */ Unk1F202C* unk_21C;
} OceffStorm; // size = 0x220

void OceffStorm_Destroy(Actor* thisx, PlayState* play); // 0x439A8C
void FUN_004ab534(Actor* thisx, PlayState* play);       // 0x4AB534, mm's OceffStorm_Draw2

#ifdef __cplusplus
}
#endif

#endif
