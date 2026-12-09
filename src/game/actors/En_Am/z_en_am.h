// The Armos. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Am/z_en_am.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_AM_H
#define MM3D_Z_EN_AM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnAm;

#define OBJECT_AM_LIMB_MAX 5

typedef enum EnAmBodyPart {
    /*  0 */ ENAM_BODYPART_0,
    /*  1 */ ENAM_BODYPART_1,
    /*  2 */ ENAM_BODYPART_2,
    /*  3 */ ENAM_BODYPART_3,
    /*  4 */ ENAM_BODYPART_4,
    /*  5 */ ENAM_BODYPART_5,
    /*  6 */ ENAM_BODYPART_6,
    /*  7 */ ENAM_BODYPART_7,
    /*  8 */ ENAM_BODYPART_8,
    /*  9 */ ENAM_BODYPART_9,
    /* 10 */ ENAM_BODYPART_10,
    /* 11 */ ENAM_BODYPART_11,
    /* 12 */ ENAM_BODYPART_12,
    /* 13 */ ENAM_BODYPART_MAX
} EnAmBodyPart;

typedef void (*EnAmActionFunc)(struct EnAm*, PlayState*);

typedef struct EnAm {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ SkelJoint jointTable[OBJECT_AM_LIMB_MAX];
    /* 0x388 */ SkelJoint morphTable[OBJECT_AM_LIMB_MAX];
    /* 0x48C */ void* model2;         // MM3D's second model, which skelAnime2 draws
    /* 0x490 */ SkelAnime skelAnime2; // MM3D's second skeleton, animated along with skelAnime
    /* 0x518 */ char unk_518[0x4];
    /* 0x51C */ SkelJoint jointTable2[OBJECT_AM_LIMB_MAX];
    /* 0x620 */ SkelJoint morphTable2[OBJECT_AM_LIMB_MAX];
    /* 0x724 */ EnAmActionFunc actionFunc;
    /* 0x728 */ u8 textureBlend; // 0 = statue textures, 255 = enemy textures
    /* 0x72A */ s16 explodeTimer;
    /* 0x72C */ s16 returnHomeTimer; // counts down till the Armos returns to its spawn position
    /* 0x72E */ s16 unkFlag;
    /* 0x730 */ s16 armosYaw;
    /* 0x734 */ f32 speed; // the Armos's hopping speed
    /* 0x738 */ f32 drawDmgEffAlpha;
    /* 0x73C */ f32 drawDmgEffScale;
    /* 0x740 */ Vec3f bodyPartsPos[ENAM_BODYPART_MAX];
    /* 0x7DC */ ColliderCylinder enemyCollider;
    /* 0x834 */ ColliderCylinder interactCollider;
} EnAm;

#define ARMOS_ANIM_HOP ((struct AnimationHeader*)0) // mm's gArmosHopAnim

#define ARMOS_ANIM_PUSHED_BACK ((struct AnimationHeader*)1) // mm's gArmosPushedBackAnim

void func_808B0208(EnAm* self, PlayState* play); // 0x2BD6C0
void func_808AFF9C(EnAm* self);                  // 0x30B324
void func_808B0358(EnAm* self);                  // 0x30CB94
void func_808B04A8(EnAm* self, PlayState* play); // 0x3BC418
void func_808B066C(EnAm* self, PlayState* play); // 0x316D7C
void func_808B03C0(EnAm* self, PlayState* play); // 0x5737D0
void func_808B0894(EnAm* self, PlayState* play); // 0x54DA5C

void EnAm_RemoveEnemyTexture(EnAm* self, PlayState* play);                // 0x56B1C4
void EnAm_ApplyEnemyTexture(EnAm* self, PlayState* play);                 // 0x25307C
void EnAm_Init(Actor* thisx, PlayState* play);                            // 0x2D9964
void func_808B05C8(EnAm* self, PlayState* play);                          // 0x2A6654
void func_808B0508(EnAm* self, PlayState* play);                          // 0x2C850C
void func_808B07A8(EnAm* self, PlayState* play);                          // 0x277794
void func_808B0B4C(EnAm* self, PlayState* play);                          // 0x27CDAC
void EnAm_PostLimbDraw(s32 arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x26B184

#ifdef __cplusplus
}
#endif

#endif
