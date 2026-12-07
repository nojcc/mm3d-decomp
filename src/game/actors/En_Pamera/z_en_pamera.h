// Pamela, the girl at the Music Box House. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Pamera/z_en_pamera.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PAMERA_H
#define MM3D_Z_EN_PAMERA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPamera;

typedef void (*EnPameraActionFunc)(struct EnPamera*, PlayState*);

typedef struct EnPamera {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2DC */ char unk_2DC[0x944];
    /* 0xC20 */ s32 animIndex; // MM3D's: the animation EnPamera_ChangeAnim last set
    /* 0xC24 */ EnPameraActionFunc actionFunc;
    /* 0xC28 */ char unk_C28[0x4];
    /* 0xC2C */ Vec3s* pathPoints;
} EnPamera;

#define PAMELA_ANIM_1 1

extern AnimationInfo sEnPameraAnimationInfo[]; // 0x0067FF84, mm's sAnimationInfo

void func_80BD8B70(EnPamera* self, PlayState* play); // 0x3FFFE4

#ifdef __cplusplus
}
#endif

#endif
