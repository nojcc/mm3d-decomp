// The Great Fairy. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Dy_Yoseizo/z_bg_dy_yoseizo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_DY_YOSEIZO_H
#define MM3D_Z_BG_DY_YOSEIZO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgDyYoseizo;

typedef void (*BgDyYoseizoActionFunc)(struct BgDyYoseizo*, PlayState*);

typedef struct BgDyYoseizo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ BgDyYoseizoActionFunc actionFunc;
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xB04];
    /* 0xD8C */ Actor* beam; // mm's EnDyExtra* beam
    /* 0xD90 */ f32 unk2EC;  // mm's name, after its offset there
    /* 0xD94 */ f32 unk2F0;  // likewise
    /* 0xD98 */ f32 unk2F4;  // likewise
    /* 0xD9C */ s16 unk2F8;  // likewise
    /* 0xD9E */ s16 eyeIndex;
    /* 0xDA0 */ s16 mouthIndex;
    /* 0xDA2 */ s16 blinkTimer;
    /* 0xDA4 */ s16 timer;
    /* 0xDA6 */ u16 unk302;
} BgDyYoseizo;

// Indices of sBgDyYoseizoAnimations; MM3D's table is longer than mm's.
#define GREATFAIRY_ANIM_START_GIVING_UPGRADE 0
#define GREATFAIRY_ANIM_LAYING_DOWN 4
#define GREATFAIRY_ANIM_SHOWING_ITEM 5
#define GREATFAIRY_ANIM_SPIN_LAY_DOWN 9 // mm's 2

#define NA_SE_VO_FR_SMILE_0 0x1000852
#define NA_SE_VO_FR_LAUGH_0 0x1000851
#define NA_SE_EV_GREAT_FAIRY_VANISH 0x10002D6

extern struct AnimationHeader* sBgDyYoseizoAnimations[]; // 0x0065CB80, mm's sAnimations; the animations by index

void func_80A0B35C(BgDyYoseizo* self, PlayState* play);           // 0x26DD20
void func_80A0B500(BgDyYoseizo* self, PlayState* play);           // 0x332688
void func_80A0AE1C(BgDyYoseizo* self, PlayState* play);           // 0x26DED8
void func_80A0B078(BgDyYoseizo* self, PlayState* play);           // 0x2BE480
void func_80A0B184(BgDyYoseizo* self, PlayState* play);           // 0x3327B8
void func_80A0B290(BgDyYoseizo* self, PlayState* play);           // 0x33252C
extern const char D_00621FC4[];                                   // the name of the cutscene that func_80A0B290 tests
void BgDyYoseizo_TrainPlayer(BgDyYoseizo* self, PlayState* play); // 0x259640

// 13 off, the game's length. The bob, the 1.5 play speed and the timer of 180 match. The 13 words are the
// spawn's argument setup: the zero, the player position and the 200 are scheduled apart from the game.
static inline void BgDyYoseizo_Bob(BgDyYoseizo* self, PlayState* play) {
    self->actor.shape.yOffset = Math_SinS(play->gameplayFrames * 2.0f / 3.0f * 1000) * 15.0f;
}

#ifdef __cplusplus
}
#endif

#endif
