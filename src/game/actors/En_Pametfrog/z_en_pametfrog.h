// Gekko, the frog of the Woodfall Temple. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Pametfrog/z_en_pametfrog.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PAMETFROG_H
#define MM3D_Z_EN_PAMETFROG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPametfrog;

typedef void (*EnPametfrogActionFunc)(struct EnPametfrog*, PlayState*);

typedef struct EnPametfrog {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x1];
    /* 0x281 */ u8 unk_281; // MM3D's: cleared with the rear on the Snapper
    /* 0x282 */ char unk_282[0x88A];
    /* 0xB0C */ EnPametfrogActionFunc actionFunc;
    /* 0xB10 */ char unk_B10[0x4];
    /* 0xB14 */ s16 csId;
    /* 0xB16 */ char unk_B16[0x8];
    /* 0xB1E */ s16 subCamId;
} EnPametfrog;

typedef enum EnPametfrogParam {
    /* 3 */ GEKKO_ON_SNAPPER = 3
} EnPametfrogParam;

// MM3D's animations are indices (FUN_0050f550).
#define GEKKO_ANIM_STANDING_IDLE ((struct AnimationHeader*)16)   // mm's gGekkoStandingIdleAnim
#define GEKKO_ANIM_LAND_ON_SNAPPER ((struct AnimationHeader*)20) // mm's gGekkoLandOnSnapperAnim
#define GEKKO_ANIM_WIGGLE ((struct AnimationHeader*)21)          // mm's gGekkoWiggleAnim

#define SUB_CAM_ID_DONE 0

void EnPametfrog_RearOnSnapperRise(EnPametfrog* self, PlayState* play); // 0x305258
void EnPametfrog_RearOnSnapper(EnPametfrog* self, PlayState* play);     // 0x3052D0
void EnPametfrog_RearOnSnapperWave(EnPametfrog* self, PlayState* play); // 0x53F11C

#ifdef __cplusplus
}
#endif

#endif
