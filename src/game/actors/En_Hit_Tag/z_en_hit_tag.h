// A hidden spot that drops rupees when hit. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hit_Tag/z_en_hit_tag.h; its fields at MM3D's offsets (Actor is 0x1F8 bytes).
#ifndef MM3D_Z_EN_HIT_TAG_H
#define MM3D_Z_EN_HIT_TAG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHitTag;

typedef void (*EnHitTagActionFunc)(struct EnHitTag*, PlayState*);

#define ENHITTAG_GET_SWITCH_FLAG(thisx) (((thisx)->params & 0xFE00) >> 9)

typedef struct EnHitTag {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ EnHitTagActionFunc actionFunc;
} EnHitTag; // size = 0x254

#ifdef __cplusplus
}
#endif

#endif
