// The butterfly. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Butte/z_en_butte.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BUTTE_H
#define MM3D_Z_EN_BUTTE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnButte;

typedef void (*EnButteActionFunc)(struct EnButte*, PlayState*);

typedef struct EnButte {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x238];
    /* 0x430 */ EnButteActionFunc actionFunc;
    /* 0x434 */ s16 unk_24C;
    /* 0x436 */ s8 unk_24E; // MM3D reads it with ldrsb (mm's is a u8)
} EnButte;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 unk_10;
} EnButteStruct; // size = 0x14

extern EnButteStruct D_8091D324[]; // 0x0067205C, a static of this file

void func_8091C748(EnButte* self);                  // 0x314BA8
void func_8091C794(EnButte* self, PlayState* play); // 0x590F60

#ifdef __cplusplus
}
#endif

#endif
