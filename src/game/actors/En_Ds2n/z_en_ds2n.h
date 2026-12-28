// The potion shop owner from Ocarina of Time (unused). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ds2n/z_en_ds2n.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DS2N_H
#define MM3D_Z_EN_DS2N_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDs2n;

typedef void (*EnDs2nActionFunc)(struct EnDs2n*, PlayState*);

// MM3D's offsets.
typedef struct EnDs2n {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider; // unused
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ EnDs2nActionFunc actionFunc;
    /* 0x2E0 */ s16 fidgetTableY[34]; // one per limb; EnDs2n_Idle steps both (SubS_UpdateFidgetTables)
    /* 0x324 */ s16 fidgetTableZ[34];
    /* 0x368 */ Vec3s headRot;
    /* 0x36E */ Vec3s torsoRot;
    /* 0x374 */ s16 blinkState;
    /* 0x376 */ s16 blinkTimer;
} EnDs2n;

typedef enum EnDs2nAnimation {
    /* 0 */ ENDS2N_ANIM_IDLE,
    /* 1 */ ENDS2N_ANIM_MAX
} EnDs2nAnimation;

extern AnimationInfo sEnDs2nAnimationInfo[]; // 0x00674EB4, mm's sAnimationInfo

void EnDs2n_Idle(EnDs2n* self, PlayState* play);   // 0x529D24
void FUN_00370a84(Actor* thisx, PlayState* play);  // 0x370A84, mm's EnDs2n_Destroy
void EnDs2n_Update(Actor* thisx, PlayState* play); // 0x3CD47C

#ifdef __cplusplus
}
#endif

#endif
