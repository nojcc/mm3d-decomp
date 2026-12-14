// A Twinmold larva. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tanron6/z_en_tanron6.h; its fields at MM3D's offsets (Actor is 0x1F8 bytes).
#ifndef MM3D_Z_EN_TANRON6_H
#define MM3D_Z_EN_TANRON6_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTanron6;

typedef void (*EnTanron6ActionFunc)(struct EnTanron6*, PlayState*);

typedef struct EnTanron6 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_144[0xB8];
    /* 0x2B0 */ EnTanron6ActionFunc actionFunc;
} EnTanron6;

void EnTanron6_Update(Actor* thisx, PlayState* play); // 0x4626D4

#ifdef __cplusplus
}
#endif

#endif
