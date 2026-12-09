// A purple-clad Gerudo pirate. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ge2/z_en_ge2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GE2_H
#define MM3D_Z_EN_GE2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGe2;

typedef void (*EnGe2ActionFunc)(struct EnGe2*, PlayState*);

#define GERUDO_PURPLE_GET_EXIT(thisx) (((thisx)->params) & 0x1F) //!< Exit to send Player to when caught

typedef struct EnGe2 {
    /* 0x000 */ Actor actor;       // mm's picto.actor
    /* 0x1F8 */ char unk_1F8[0x4]; // mm's picto.validationFunc
    /* 0x1FC */ ColliderCylinder collider;
    /* 0x254 */ char unk_254[0x4];
    /* 0x258 */ SkelAnime skelAnime;
    /* 0x2E0 */ char unk_2E0[0x8DC];
    /* 0xBBC */ s16 eyeIndex;
    /* 0xBBE */ s16 blinkTimer;
    /* 0xBC0 */ struct Path* path;
    /* 0xBC4 */ s32 curPointIndex;
    /* 0xBC8 */ u16 stateFlags;
    /* 0xBCA */ s16 yawTarget;
    /* 0xBCC */ f32 verticalDetectRange;
    /* 0xBD0 */ u8 timer;
    /* 0xBD1 */ u8 detectedStatus;
    /* 0xBD2 */ s16 cueId;
    /* 0xBD4 */ s16 unk304; // mm's name, after its offset there
    /* 0xBD6 */ s16 screamTimer;
    /* 0xBD8 */ EnGe2ActionFunc actionFunc;
} EnGe2;

void EnGe2_TurnToPlayerFast(EnGe2* self, PlayState* play); // 0x57CFC4
void EnGe2_CapturePlayer(EnGe2* self, PlayState* play);    // 0x33F970

#ifdef __cplusplus
}
#endif

#endif
