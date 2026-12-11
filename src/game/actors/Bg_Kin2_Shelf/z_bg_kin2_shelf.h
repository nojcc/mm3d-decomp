// The sliding shelves in the Oceanside Spider House. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Kin2_Shelf/z_bg_kin2_shelf.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_KIN2_SHELF_H
#define MM3D_Z_BG_KIN2_SHELF_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgKin2Shelf;

typedef void (*BgKin2ShelfActionFunc)(struct BgKin2Shelf*, PlayState*);

#define BGKIN2SHELF_GET_1(thisx) ((thisx)->params & 1)

typedef struct BgKin2Shelf {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgKin2ShelfActionFunc actionFunc;
    /* 0x210 */ f32 unk_160;
    /* 0x214 */ u8 unk_164;
    /* 0x215 */ s8 unk_165;
    /* 0x216 */ s8 unk_166;
    /* 0x217 */ s8 unk_167;
} BgKin2Shelf;

#define NA_SE_SY_TRE_BOX_APPEAR 0x1000773 // MM3D's id

extern f32 D_80B70750[]; // 0x0065DE64, mm's D_80B70750; not from C yet
extern f32 D_80B70758[]; // 0x0065DE6C, mm's D_80B70758; not from C yet

void func_80B700A8(BgKin2Shelf* self);                  // 0x31198C
void func_80B700C0(BgKin2Shelf* self, PlayState* play); // 0x581CB8
void func_80B70230(BgKin2Shelf* self, PlayState* play); // 0x287A68
void func_80B704B4(BgKin2Shelf* self, PlayState* play); // 0x287C20

#ifdef __cplusplus
}
#endif

#endif
