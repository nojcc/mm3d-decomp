// A rock or boulder that can be lifted. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ishi/z_en_ishi.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ISHI_H
#define MM3D_Z_EN_ISHI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnIshi;

typedef void (*EnIshiActionFunc)(struct EnIshi*, PlayState*);

// dual objects: this actor can use field_keep or object_ishi
#define ENISHI_GET_USE_OBJECT(thisx) (((thisx)->params >> 3) & 1)

typedef struct EnIshi {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ EnIshiActionFunc actionFunc;
} EnIshi;

extern s16 sEnIshiObjectIds[];            // 0x0067A59A, mm's sObjectIds
extern s16 sIshiSmallRockDebrisScales[6]; // 0x0067A65C
#ifdef __cplusplus
}
#endif

#endif
