// Dexihand, the grabbing hand in water. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Wdhand/z_en_wdhand.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_WDHAND_H
#define MM3D_Z_EN_WDHAND_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define EN_WDHAND_NUM_SEGMENTS 3

#define DEXIHAND_ANIM_IDLE ((struct AnimationHeader*)3) // mm's gDexihandIdleAnim, an index

struct EnWdhand;

typedef void (*EnWdhandActionFunc)(struct EnWdhand*, PlayState*);

// MM3D's offsets.
typedef struct EnWdhand {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x2DC];
    /* 0x55C */ EnWdhandActionFunc actionFunc;
    /* 0x560 */ s16 limbIndexBeforeCut;
    /* 0x562 */ s16 limbIndexAfterCut;
    /* 0x564 */ s16 timer;
    /* 0x566 */ Vec3s limbRotations[EN_WDHAND_NUM_SEGMENTS + 1];
    /* 0x57E */ char unk_57E[0x2];
    /* 0x580 */ f32 globalLimbScaleFactor;
} EnWdhand;

void EnWdhand_FailedToGrabPlayer(EnWdhand* self, PlayState* play); // 0x24F5F0
void EnWdhand_SetupIdle(EnWdhand* self);                           // 0x30BC7C
void EnWdhand_ReturnToIdle(EnWdhand* self, PlayState* play);       // 0x27E758
void EnWdhand_Idle(EnWdhand* self, PlayState* play);               // 0x56D84C

#ifdef __cplusplus
}
#endif

#endif
