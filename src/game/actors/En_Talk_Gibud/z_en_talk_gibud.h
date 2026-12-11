// The Gibdos of Ikana Canyon's well who ask for an item. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Talk_Gibud/z_en_talk_gibud.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TALK_GIBUD_H
#define MM3D_Z_EN_TALK_GIBUD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTalkGibud;

typedef void (*EnTalkGibudActionFunc)(struct EnTalkGibud*, PlayState*);

// MM3D's offsets.
typedef struct EnTalkGibud {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2D8 */ char unk_2D8[0x1];
    /* 0x2D9 */ u8 unk_2D9; // MM3D's: cleared with the change to the walk
    /* 0x2DA */ char unk_2DA[0x2];
    /* 0x2DC */ EnTalkGibudActionFunc actionFunc;
    /* 0x2E0 */ char unk_2E0[0x7BA];
    /* 0xA9A */ Vec3s headRot;
    /* 0xAA0 */ Vec3s torsoRot;
    /* 0xAA6 */ s16 headShakeTimer; // mm's is in a union of timers
} EnTalkGibud;

#define EN_TALK_GIBUD_ANIM_IDLE 9
#define EN_TALK_GIBUD_ANIM_WALK 10

extern AnimationInfo sEnTalkGibudAnimationInfo[]; // 0x00684F90, mm's sAnimationInfo

void EnTalkGibud_TurnAwayAndShakeHead(EnTalkGibud* self, PlayState* play); // 0x3D5CF8
void EnTalkGibud_AttemptPlayerFreeze(EnTalkGibud* self, PlayState* play);  // 0x3D5B2C
// mm's EnTalkGibud_GrabFail; the game has two copies of its code (FUN_0045d990, EnRailgibud's).
void FUN_00483338(EnTalkGibud* self, PlayState* play); // 0x483338

#ifdef __cplusplus
}
#endif

#endif
