// A seahorse. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ot/z_en_ot.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_OT_H
#define MM3D_Z_EN_OT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SEAHORSE_PARAMS(type, pathIndex, switchFlag) \
    (((pathIndex) & 0x7F) | (((switchFlag) & 0x7F) << 7) | (((type) & 3) << 0xE))

typedef enum SeahorseType {
    /* 0 */ SEAHORSE_TYPE_0,
    /* 1 */ SEAHORSE_TYPE_1,
    /* 2 */ SEAHORSE_TYPE_2
} SeahorseType;

struct EnOt;

typedef void (*EnOtActionFunc)(struct EnOt*, PlayState*);

typedef enum SeahorseAnimation {
    /* 0 */ SEAHORSE_ANIM_0
} SeahorseAnimation;

typedef struct EnOt {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnOtActionFunc actionFunc;
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x5AC];
    /* 0x830 */ s32 animIndex;
    /* 0x834 */ char unk_834[0x6C];
    /* 0x8A0 */ u16 unk_32C; // mm's name, after its offset there; likewise below
    /* 0x8A2 */ char unk_8A2[0x5E];
    /* 0x900 */ u8 unk_384;
} EnOt;

extern AnimationSpeedInfo sEnOtAnimationSpeedInfo[]; // 0x00624E58, mm's sAnimationSpeedInfo

void func_80B5CEC8(EnOt* self, PlayState* play); // 0x30C814

#ifdef __cplusplus
}
#endif

#endif
