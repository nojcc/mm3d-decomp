// Viscen, the captain of the guard. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Baisen/z_en_baisen.h, as far as the C in this repository reads it.
#ifndef MM3D_Z_EN_BAISEN_H
#define MM3D_Z_EN_BAISEN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBaisen;

typedef void (*EnBaisenActionFunc)(struct EnBaisen*, PlayState*);

typedef struct EnBaisen {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x680];
    /* 0x904 */ EnBaisenActionFunc actionFunc;
    /* 0x908 */ char unk_908[0x2];
    /* 0x90A */ s16 headRotX; // mm's names, 0x68C after their offsets there; likewise below
    /* 0x90C */ char unk_90C[0x4];
    /* 0x910 */ s16 headRotXTarget;
    /* 0x912 */ char unk_912[0x2];
    /* 0x914 */ s32 animIndex; // mm's 0x288
    /* 0x918 */ s32 paramCopy;
    /* 0x91C */ char unk_91C[0x8];
    /* 0x924 */ f32 animEndFrame;
    /* 0x928 */ s16 unk29C; // mm's name, after its offset there
    /* 0x92A */ s16 unk29E; // mm's names, after their offsets there
    /* 0x92C */ s16 textIdIndex;
    /* 0x92E */ char unk_92E[0x2];
    /* 0x930 */ Actor* targetActor; // mm's 0x2A4; EnDt_FinishMeetingCutscene sets it
    /* 0x934 */ Actor* heishiPointer;
    /* 0x938 */ s32 cutsceneState;
    /* 0x93C */ ColliderCylinder collider;
} EnBaisen; // size = 0x994

#define ENBAISEN_ANIM_0 0
#define ENBAISEN_ANIM_1 1
#define ENBAISEN_ANIM_2 2
#define ENBAISEN_ANIM_3 3 // MM3D's
#define ENBAISEN_ANIM_4 4 // MM3D's

extern u16 sEnBaisenTextIds[]; // 0x006709B0, mm's sTextIds

void EnBaisen_ChangeAnim(EnBaisen* self, s32 animIndex); // 0x2F6778
void FUN_003cb38c(Actor* thisx, PlayState* play);        // 0x3CB38C, mm's EnBaisen_Destroy
void func_80BE87FC(EnBaisen* self);                      // 0x30B978
void func_80BE887C(EnBaisen* self, PlayState* play);     // 0x56D1BC
void func_80BE89D8(EnBaisen* self, PlayState* play);     // 0x56821C
void func_80BE8AAC(EnBaisen* self, PlayState* play);     // 0x2C6CF4

#ifdef __cplusplus
}
#endif

#endif
