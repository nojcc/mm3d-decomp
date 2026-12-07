// The Tektite actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tite/z_en_tite.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TITE_H
#define MM3D_Z_EN_TITE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EnTiteParam {
    /* -4 */ ENTITE_MINUS_4 = -4,
    /* -3 */ ENTITE_MINUS_3,
    /* -2 */ ENTITE_MINUS_2,
    /* -1 */ ENTITE_MINUS_1,
    /*  0 */ ENTITE_MINUS_0
} EnTiteParam;

typedef struct EnTite {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
} EnTite; // size = 0x280 (at least)

void func_80893A9C(EnTite* self, PlayState* play); // 0x4726FC
void func_80893ED4(EnTite* self);                  // 0x30B750
void func_808945EC(EnTite* self);                  // 0x44410C
void func_80894024(EnTite* self, PlayState* play); // 0x337C20
void func_8089408C(EnTite* self, PlayState* play); // 0x2FDDF0

#ifdef __cplusplus
}
#endif

#endif
