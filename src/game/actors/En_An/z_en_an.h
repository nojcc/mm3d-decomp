// Anju. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_An/z_en_an.h and z_en_an.c (the animation enum), as far as the functions in this
// directory read it.
#ifndef MM3D_Z_EN_AN_H
#define MM3D_Z_EN_AN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EnAnAnimation {
    /* -1 */ ENAN_ANIM_NONE = -1,
    /*  0 */ ENAN_ANIM_HOLD_HANDS,
    /*  1 */ ENAN_ANIM_IDLE,
    /*  2 */ ENAN_ANIM_IDLE_MORPH,
    /*  3 */ ENAN_ANIM_BOW,
    /*  4 */ ENAN_ANIM_BOW_MORPH,
    /*  5 */ ENAN_ANIM_SURPRISED,
    /*  6 */ ENAN_ANIM_LOOK_UP_RELIEVED,
    /*  7 */ ENAN_ANIM_WALK,
    /*  8 */ ENAN_ANIM_WALK2,
    /*  9 */ ENAN_ANIM_SIT,
    /* 10 */ ENAN_ANIM_SIT_MORPH
} EnAnAnimation;

typedef struct EnAn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xCF8];
    /* 0xF7C */ u16 stateFlags;
    /* 0xF7E */ char unk_F7E[0x6];
    /* 0xF84 */ f32 animPlaySpeed;
    /* 0xF88 */ char unk_F88[0x28];
    /* 0xFB0 */ s16 unk_FB0; // mm's msgEventState; also the step of the animations FUN_00520a2c plays
    /* 0xFB2 */ s16 unk_FB2; // the step of the animations FUN_0029c824 plays
    /* 0xFB4 */ char unk_FB4[0x4];
    /* 0xFB8 */ s32 animIndex;
} EnAn;

extern AnimationInfoS sEnAnAnimationInfo[]; // 0x0066FA84, mm's sAnimationInfo

s32 EnAn_ChangeAnim(EnAn* self, PlayState* play, s32 animIndex);           // 0x28FA18
s32 EnAn_MsgEvent_AttendGoron(Actor* thisx, PlayState* play);              // 0x2B3774
s32 EnAn_MsgEvent_ReceiveLetterFromPostman(Actor* thisx, PlayState* play); // 0x2B3C34

#ifdef __cplusplus
}
#endif

#endif
