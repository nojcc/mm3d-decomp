// The beam of light that makes the Elegy of Emptiness statue. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Eff_Change/z_eff_change.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EFF_CHANGE_H
#define MM3D_Z_EFF_CHANGE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EffChange;

typedef void (*EffChangeActionFunc)(struct EffChange*, PlayState*);

typedef struct EffChange {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Model* model; // made by the init function (FUN_001f4fec)
    /* 0x1FC */ char unk_1FC[0x92];
    /* 0x28E */ s16 step;
    /* 0x290 */ char unk_290[0x3];
    /* 0x293 */ u8 unk_293;
    /* 0x294 */ char unk_294[0x4];
    /* 0x298 */ EffChangeActionFunc actionFunc;
} EffChange; // size = 0x29C

void FUN_00451620(Actor* thisx, PlayState* play);    // 0x451620, mm's EffChange_Update
void FUN_00518828(EffChange* self, PlayState* play); // 0x518828, mm's func_80A4C5CC

#ifdef __cplusplus
}
#endif

#endif
