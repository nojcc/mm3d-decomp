// An invisible rupee. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Invisible_Ruppe/z_en_invisible_ruppe.h; its fields at MM3D's offsets (Actor is 0x1F8
// bytes).
#ifndef MM3D_Z_EN_INVISIBLE_RUPPE_H
#define MM3D_Z_EN_INVISIBLE_RUPPE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnInvisibleRuppe;

typedef void (*EnInvisibleRuppeActionFunc)(struct EnInvisibleRuppe*, PlayState*);

#define INVISIBLERUPPE_GET_3(thisx) ((thisx)->params & 3)
#define INVISIBLERUPPE_GET_SWITCH_FLAG(thisx) (((thisx)->params & 0x1FC) >> 2)

#define INVISIBLERUPPE_SWITCH_FLAG_NONE 0x7F

typedef struct EnInvisibleRuppe {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ s16 switchFlag;
    /* 0x252 */ s16 unk_192;
    /* 0x254 */ EnInvisibleRuppeActionFunc actionFunc;
} EnInvisibleRuppe; // size = 0x258

void func_80C259E8(EnInvisibleRuppe* self, PlayState* play); // 0x47ED80

#ifdef __cplusplus
}
#endif

#endif
