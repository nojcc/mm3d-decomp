// A Bombers member playing hide-and-seek. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bomjimb/z_en_bomjimb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOMJIMB_H
#define MM3D_Z_EN_BOMJIMB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBomjimb;

typedef void (*EnBomjimbActionFunc)(struct EnBomjimb*, PlayState*);

typedef struct EnBomjimb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x968];
    /* 0xB60 */ EnBomjimbActionFunc actionFunc;
    /* 0xB64 */ char unk_B64[0x8];
    /* 0xB6C */ s16 unk_290; // mm's name, after its offset there
    /* 0xB6E */ char unk_B6E[0x38];
    /* 0xBA6 */ s16 unk_2CA; // likewise
} EnBomjimb;

void func_80C02A14(EnBomjimb* self, PlayState* play); // 0x568CFC

#ifdef __cplusplus
}
#endif

#endif
