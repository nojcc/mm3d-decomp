// The Bad Bat. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bat/z_en_bat.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BAT_H
#define MM3D_Z_EN_BAT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBat;

typedef void (*EnBatActionFunc)(struct EnBat*, PlayState*);

#define BAD_BAT_BODYPART_MAX 3

typedef struct EnBat {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnBatActionFunc actionFunc;
    /* 0x1FC */ u8 drawDmgEffType;
    /* 0x1FD */ u8 paramFlags;
    /* 0x1FE */ s16 switchFlag;
    /* 0x200 */ s16 timer;
    /* 0x202 */ s16 pitchTarget;
    /* 0x204 */ s16 yawTarget;
    /* 0x206 */ char unk_206[0xA];
    /* 0x210 */ f32 drawDmgEffAlpha;
    /* 0x214 */ Vec3f bodyPartsPos[BAD_BAT_BODYPART_MAX];
    /* 0x238 */ ColliderSphere collider;
    /* 0x2A0 */ SkelAnime skelAnime; // MM3D's; mm's bat has no skeleton
} EnBat;

#define BAD_BAT_PARAMFLAG_CHECK_HEIGHTREL (1 << 1)
#define BAD_BAT_MAX_NUMBER_ATTACKING 3

#define NA_SE_EN_BAT_FLY 0x10004A9 // SFX_FLAG folded in

void EnBat_DiveAttack(EnBat* self, PlayState* play); // 0x270D78
void EnBat_FlyIdle(EnBat* self, PlayState* play);    // 0x53B060
void FUN_0031c1d0(Actor* thisx, PlayState* play);    // 0x31C1D0, mm's EnBat_Destroy

#ifdef __cplusplus
}
#endif

#endif
