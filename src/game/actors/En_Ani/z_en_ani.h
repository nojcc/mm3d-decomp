// The carpenter's apprentice stuck in the tree on the Clock Town outskirts. From zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, src/overlays/actors/ovl_En_Ani/z_en_ani.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ANI_H
#define MM3D_Z_EN_ANI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnAni;

typedef void (*EnAniActionFunc)(struct EnAni*, PlayState*);
typedef void (*EnAniBlinkFunc)(struct EnAni*);

typedef struct EnAni {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider1;
    /* 0x250 */ ColliderCylinder collider2;
    /* 0x2A8 */ char unk_2A8[0x4];
    /* 0x2AC */ SkelAnime skelAnime;
    /* 0x334 */ char unk_334[0x80C];
    /* 0xB40 */ Vec3s headRot;
    /* 0xB46 */ Vec3s torsoRot; // unused
    /* 0xB4C */ u16 stateFlags;
    /* 0xB4E */ s16 unk2EE; // assigned to zero in init, never used after
    /* 0xB50 */ s16 treeReachTimer;
    /* 0xB52 */ char unk_B52[0x2];
    /* 0xB54 */ EnAniBlinkFunc blinkFunc;
    /* 0xB58 */ s16 eyeState;
    /* 0xB5A */ s16 blinkTimer;
    /* 0xB5C */ EnAniActionFunc actionFunc;
} EnAni;

#define ANI_STATE_WRITHING (1 << 1)

// MM3D's animations are indices.
#define ANI_ANIM_LANDING_THEN_STANDING_UP ((struct AnimationHeader*)8)      // mm's gAniLandingThenStandingUpAnim
#define ANI_ANIM_HOLDING_FOOT_WRITHING_IN_PAIN ((struct AnimationHeader*)3) // mm's gAniHoldingFootWrithingInPainAnim

#define NA_SE_IT_HAMMER_HIT 0x10001F1

#define EVENTINF_14 0x14
#define SET_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] |= (1 << ((flag) & 0xF)))

void EnAni_LandOnFoot(EnAni* self, PlayState* play);   // 0x415C34
void EnAni_FallToGround(EnAni* self, PlayState* play); // 0x38340C
void EnAni_IdleInPain(EnAni* self, PlayState* play);   // 0x3BF578
void EnAni_WaitForEyeOpen(EnAni* self);                // 0x2BF768

#ifdef __cplusplus
}
#endif

#endif
