// A bug from a bottle. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Insect/z_en_insect.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_INSECT_H
#define MM3D_Z_EN_INSECT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnInsect;

typedef void (*EnInsectActionFunc)(struct EnInsect*, PlayState*);

#define BUG_LIMB_MAX 9

#define GAMEPLAY_KEEP_SKEL_0527A0 ((void*)50)                   // mm's gameplay_keep_Skel_0527A0, an index
#define GAMEPLAY_KEEP_ANIM_05140C ((struct AnimationHeader*)15) // mm's gameplay_keep_Anim_05140C, an index

// MM3D's frame count converted to the N64 game's 20 frames a second, rounded away from zero.
#define N64_FRAMES(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

#define INSECT_FLAG_0 (1 << 0)
#define INSECT_FLAG_IS_SHORT_LIVED (1 << 2)
#define INSECT_FLAG_UNCATCHABLE (1 << 3)
#define INSECT_FLAG_SOIL_CLOSE (1 << 5)
#define INSECT_FLAG_CRAWLING (1 << 8)

typedef struct EnInsect {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderJntSph collider;
    /* 0x218 */ ColliderJntSphElement colliderElements[1];
    /* 0x268 */ SkelAnime skelAnime;
    /* 0x2F0 */ char unk_2F0[0x4];
    /* 0x2F4 */ SkelJoint jointTable[BUG_LIMB_MAX];
    /* 0x4C8 */ SkelJoint morphTable[BUG_LIMB_MAX];
    /* 0x69C */ EnInsectActionFunc actionFunc;
    /* 0x6A0 */ u16 insectFlags;
    /* 0x6A2 */ s16 unk_30E;
    /* 0x6A4 */ s16 unk_310;
    /* 0x6A6 */ s16 actionTimer;
    /* 0x6A8 */ s16 lifeTimer;
    /* 0x6AA */ s16 crawlSoundDelay;
} EnInsect; // size = 0x6AC

void EnInsect_Init(Actor* thisx, PlayState* play);            // 0x3A0318
void FUN_003a052c(Actor* thisx, PlayState* play);             // 0x3A052C
void EnInsect_Update(Actor* thisx, PlayState* play);          // 0x3FE468
void EnInsect_Draw(Actor* thisx, PlayState* play);            // 0x3FE42C
void FUN_002ae828(EnInsect* self);                            // 0x2AE828
void FUN_002adce4(EnInsect* self);                            // 0x2ADCE4
void EnInsect_SetupWalkOnWater(EnInsect* self);               // 0x2AE8B4
void EnInsect_RunFromPlayer(EnInsect* self, PlayState* play); // 0x5235A4
void EnInsect_SlowDown(EnInsect* self, PlayState* play);      // 0x527720
void EnInsect_Crawl(EnInsect* self, PlayState* play);         // 0x5179A8
void EnInsect_WalkOnWater(EnInsect* self, PlayState* play);   // 0x528A74
void EnInsect_Caught(EnInsect* self, PlayState* play);        // 0x544D28
void EnInsect_Dig(EnInsect* self, PlayState* play);           // 0x526B38
void EnInsect_Drown(EnInsect* self, PlayState* play);         // 0x526D38

#ifdef __cplusplus
}
#endif

#endif
