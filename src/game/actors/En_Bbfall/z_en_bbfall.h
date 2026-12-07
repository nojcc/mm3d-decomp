// The red Bubble, which rises out of lava. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bbfall/z_en_bbfall.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BBFALL_H
#define MM3D_Z_EN_BBFALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBbfall;

typedef void (*EnBbfallActionFunc)(struct EnBbfall*, PlayState*);

typedef struct EnBbfall {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x364];
    /* 0x55C */ EnBbfallActionFunc actionFunc;
    /* 0x560 */ char unk_560[0x4];
    /* 0x564 */ s16 timer;
    /* 0x566 */ char unk_566[0x13E];
    /* 0x6A4 */ ColliderJntSph collider;
} EnBbfall;

#define NA_SE_EN_BUBLEFALL_APPEAR 0x1000685

void EnBbfall_Emerge(EnBbfall* self, PlayState* play); // 0x270134

#ifdef __cplusplus
}
#endif

#endif
