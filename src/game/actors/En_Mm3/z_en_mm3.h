// The Postman's counting game. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mm3/z_en_mm3.h, as far as it is used; its fields 0x850 later than mm's.
#ifndef MM3D_Z_EN_MM3_H
#define MM3D_Z_EN_MM3_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMm3;

typedef void (*EnMm3ActionFunc)(struct EnMm3*, PlayState*);

typedef struct EnMm3 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2D4];
    /* 0x4CC */ EnMm3ActionFunc actionFunc;
    /* 0x4D0 */ char unk_4D0[0x620];
    /* 0xAF0 */ Vec3s headRot;
    /* 0xAF6 */ Vec3s torsoRot;
    /* 0xAFC */ char unk_AFC[0x8];
    /* 0xB04 */ u16 unk_2B4; // mm's name, after its offset there
} EnMm3;

void func_80A6F2C8(EnMm3* self, PlayState* play); // 0x3A0010
void func_80A6F9DC(EnMm3* self, PlayState* play); // 0x2E4434

#ifdef __cplusplus
}
#endif

#endif
