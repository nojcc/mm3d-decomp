// Anju in her wedding dress. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_And/z_en_and.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_AND_H
#define MM3D_Z_EN_AND_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnAnd;

typedef void (*EnAndActionFunc)(struct EnAnd*, PlayState*);

typedef struct EnAnd {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[20]; // mm's name
    /* 0x694 */ SkelJoint morphTable[20]; // mm's name
    /* 0xAA4 */ FaceAnimations faceAnims; // MM3D's: set up by SkelAnime_SetFaceAnimations
    /* 0xC94 */ EnAndActionFunc actionFunc;
    /* 0xC98 */ u8 cueId;
    /* 0xC99 */ char unk_C99[0x2B];
    /* 0xCC4 */ u16 flags; // mm's name
    /* 0xCC6 */ char unk_CC6[0xE];
    /* 0xCD4 */ s16 blinkTimer;
    /* 0xCD6 */ s16 eyeTexIndex;
    /* 0xCD8 */ s32 animIndex;
    /* 0xCDC */ s32 prevAnimIndex;
    /* 0xCE0 */ s32 isCutscenePlaying;
    /* 0xCE4 */ char unk_CE4[0x4];
    /* 0xCE8 */ s16 unk_CE8; // MM3D's own: set when the cue's animation is 5 or later
    /* 0xCEA */ char unk_CEA[0x2];
} EnAnd; // size = 0xCEC

typedef enum {
    /* -1 */ ENAND_ANIM_NONE = -1,
    /*  0 */ ENAND_ANIM_0,
    /*  1 */ ENAND_ANIM_1,
    /*  2 */ ENAND_ANIM_2,
    /*  3 */ ENAND_ANIM_3,
    /*  4 */ ENAND_ANIM_4,
    /*  5 */ ENAND_ANIM_5,
    /*  6 */ ENAND_ANIM_6,
    /*  7 */ ENAND_ANIM_7,
    /*  8 */ ENAND_ANIM_MAX
} EnAndAnimation;

extern AnimationInfoS sEnAndAnimationInfo[]; // 0x0066FD64, mm's sAnimationInfo

void EnAnd_Init(Actor* thisx, PlayState* play);          // 0x31B478
void EnAnd_Update(Actor* thisx, PlayState* play);        // 0x38F2D0
void EnAnd_HandleCutscene(EnAnd* self, PlayState* play); // 0x52A9B0

static inline s32 EnAnd_ChangeAnim(EnAnd* self, s32 animIndex) {
    s32 didAnimChange = false;

    if (self->animIndex != animIndex) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnAndAnimationInfo, animIndex);
    }
    return didAnimChange;
}

#ifdef __cplusplus
}
#endif

#endif
