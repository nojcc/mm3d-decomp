// The Keese. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Firefly/z_en_firefly.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FIREFLY_H
#define MM3D_Z_EN_FIREFLY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFirefly;

typedef void (*EnFireflyActionFunc)(struct EnFirefly*, PlayState*);

#define KEESE_BODYPART_MAX 3 // mm's

typedef struct EnFirefly {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x4E0];
    /* 0x764 */ EnFireflyActionFunc actionFunc;
    /* 0x768 */ u8 auraType;    // KeeseAuraType
    /* 0x769 */ u8 currentType; // KeeseCurrentType
    /* 0x76A */ char unk_76A[0x1];
    /* 0x76B */ u8 drawDmgEffType;
    /* 0x76C */ s16 timer;
    /* 0x76E */ s16 pitchTarget;
    /* 0x770 */ f32 maxAltitude;
    /* 0x774 */ f32 drawDmgEffAlpha;
    /* 0x778 */ char unk_778[0xC];
    /* 0x784 */ Vec3f bodyPartsPos[KEESE_BODYPART_MAX];
    /* 0x7A8 */ ColliderSphere collider;
    /* 0x810 */ s16 unk_810; // the yaw it hangs at (FUN_0056ec70)
} EnFirefly;

void FUN_003f9f04(Actor* thisx, PlayState* play);         // 0x3F9F04, mm's EnFirefly_Destroy
void EnFirefly_SetupFlyIdle(EnFirefly* self);             // 0x2C307C
void EnFirefly_FlyAway(EnFirefly* self, PlayState* play); // 0x27B500
void EnFirefly_FlyIdle(EnFirefly* self, PlayState* play); // 0x53C030
void EnFirefly_Die(EnFirefly* self, PlayState* play);     // 0x554FEC

#ifdef __cplusplus
}
#endif

#endif
