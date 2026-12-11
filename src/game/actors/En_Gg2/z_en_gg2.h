// Darmani's ghost, leading Link to his grave. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gg2/z_en_gg2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GG2_H
#define MM3D_Z_EN_GG2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGg2;

typedef void (*EnGg2ActionFunc)(struct EnGg2*, PlayState*);

typedef struct EnGg2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2D8 */ char unk_2D8[0x9AC];
    /* 0xC84 */ EnGg2ActionFunc actionFunc;
    /* 0xC88 */ Path* path;
    /* 0xC8C */ s32 unk_1DC; // mm's name, after its offset there
    /* 0xC90 */ char unk_C90[0x14];
    /* 0xCA4 */ s16 csId;
    /* 0xCA6 */ char unk_CA6[0x8];
    /* 0xCAE */ s16 animIndex;
    /* 0xCB0 */ u8 unk_2F0;
} EnGg2;

typedef enum EnGg2Animation {
    /* 0 */ ENGG2_ANIM_0,
    /* 1 */ ENGG2_ANIM_1,
    /* 2 */ ENGG2_ANIM_2,
    /* 3 */ ENGG2_ANIM_3,
    /* 4 */ ENGG2_ANIM_4,
    /* 5 */ ENGG2_ANIM_5,
    /* 6 */ ENGG2_ANIM_6,
    /* 7 */ ENGG2_ANIM_7,
    /* 8 */ ENGG2_ANIM_8
} EnGg2Animation;

extern AnimationInfo sEnGg2AnimationInfo[]; // 0x00676B20, mm's sAnimationInfo

void func_80B3AE60(EnGg2* self, PlayState* play);                   // 0x357FE8
void func_80B3AFB0(EnGg2* self, PlayState* play);                   // 0x266564
void func_80B3B0A0(EnGg2* self, PlayState* play);                   // 0x26650C
void func_80B3B120(EnGg2* self, PlayState* play);                   // 0x2435CC
void func_80B3B21C(EnGg2* self, PlayState* play);                   // 0x298278
void func_80B3B294(EnGg2* self, PlayState* play);                   // 0x266308
void FUN_003cea40(EnGg2* self, PlayState* play);                    // 0x3CEA40
s32 EnGg2_HasReachedPoint(EnGg2* self, Path* path, s32 pointIndex); // 0x388284

#ifdef __cplusplus
}
#endif

#endif
