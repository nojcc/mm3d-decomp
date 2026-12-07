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

typedef struct EnAni {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xB4];
    /* 0x2AC */ SkelAnime skelAnime;
    /* 0x334 */ char unk_334[0x818];
    /* 0xB4C */ u16 stateFlags;
    /* 0xB4E */ char unk_B4E[0xE];
    /* 0xB5C */ EnAniActionFunc actionFunc;
} EnAni;

#define ANI_STATE_WRITHING (1 << 1)

// MM3D's animations are indices.
#define ANI_ANIM_LANDING_THEN_STANDING_UP ((struct AnimationHeader*)8) // mm's gAniLandingThenStandingUpAnim

#define NA_SE_IT_HAMMER_HIT 0x10001F1

void EnAni_LandOnFoot(EnAni* self, PlayState* play); // 0x415C34

#ifdef __cplusplus
}
#endif

#endif
