// The cucco. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Niw/z_en_niw.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_NIW_H
#define MM3D_Z_EN_NIW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnNiw;

typedef void (*EnNiwActionFunc)(struct EnNiw*, PlayState*);

typedef enum NiwAnimationIndex {
    /* 0 */ NIW_ANIM_STILL,
    /* 1 */ NIW_ANIM_HEAD_PECKING
} NiwAnimationIndex;

typedef enum NiwState {
    /* 0 */ NIW_STATE_IDLE,
    /* 1 */ NIW_STATE_ANGRY1
} NiwState;

typedef struct EnNiw {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x484];
    /* 0x67C */ EnNiwActionFunc actionFunc;
    /* 0x680 */ char unk_680[0x6];
    /* 0x686 */ s16 cuccoStormTimer; // delay between stages of summoning the storm
    /* 0x688 */ char unk_688[0x36];
    /* 0x6BE */ s16 niwState;
    /* 0x6C0 */ char unk_6C0[0xC];
    /* 0x6CC */ s16 nextAnimIndex;
} EnNiw;

void EnNiw_Upset(EnNiw* self, PlayState* play); // 0x4ADAC8

#ifdef __cplusplus
}
#endif

#endif
