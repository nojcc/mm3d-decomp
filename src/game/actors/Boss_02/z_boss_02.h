// Twinmold, the boss of Stone Tower Temple. mm's struct is in zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Boss_02/z_boss_02.h. MM3D's fight is its own, and several fields read here have no known
// counterpart there. The fields from giantsMaskCsState to subCamAtVel are mm's, 0x4A80 further on.
#ifndef MM3D_Z_BOSS_02_H
#define MM3D_Z_BOSS_02_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct Boss02;

typedef void (*Boss02ActionFunc)(struct Boss02* self, PlayState* play); // mm's

typedef struct Boss02 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x6];
    /* 0x01FE */ s16 unk_1FE[3]; // mm's unk_0146: timers, one less each frame (0x44E584)
    /* 0x0204 */ char unk_0204[0x40];
    /* 0x0244 */ u8 unk_244; // mm's unk_0194: which Twinmold the battle handler shows, the blue one unless it is 0
    /* 0x0245 */ char unk_245[0x2B];
    /* 0x0270 */ Vec3f unk_270; // its target; FUN_003c1f50, FUN_0044a760 and FUN_0028a954 set x and z
    /* 0x027C */ char unk_27C[0x4B04];
    /* 0x4D80 */ SkelAnime skelAnime;
    /* 0x4E0C */ char unk_4E0C[0xF70];
    /* 0x5D7C */ Vec3f unk_5D7C[14]; // mm's unk_147C, 23 there
    /* 0x5E24 */ Boss02ActionFunc actionFunc;
    /* 0x5E28 */ char unk_5E28[0x4];
    /* 0x5E2C */ s32 unk_5E2C; // mm's unk_1678: an index into unk_5D7C
    /* 0x5E30 */ char unk_5E30[0x968];
    /* 0x6798 */ s16 giantsMaskCsState; // mm's
    /* 0x679A */ char unk_679A[0x6];
    /* 0x67A0 */ s16 unk_67A0; // mm's unk_1D20, the cutscene's state
    /* 0x67A2 */ char unk_67A2[0xE];
    /* 0x67B0 */ Vec3f subCamAt; // mm's
    /* 0x67BC */ char unk_67BC[0xC];
    /* 0x67C8 */ Vec3f subCamAtNext; // mm's
    /* 0x67D4 */ char unk_67D4[0x8];
    /* 0x67DC */ f32 subCamAtVel; // mm's
    /* 0x67E0 */ char unk_67E0[0x28F4];
    /* 0x90D4 */ u8 unk_90D4; // while set, FUN_0044e360 draws it whatever FUN_0023d63c returns
    /* 0x90D5 */ char unk_90D5[0x13];
    /* 0x90E8 */ s32 unk_90E8; // the animation FUN_0034664c was asked for, or a negative number
    /* 0x90EC */ char unk_90EC[0x2C];
    /* 0x9118 */ s32 unk_9118;
    /* 0x911C */ s32 unk_911C; // the last frame of the animation FUN_002d376c started
    /* 0x9120 */ s32 unk_9120; // whether that was the near one
    /* 0x9124 */ char unk_9124[0x18];
    /* 0x913C */ f32 unk_913C;
} Boss02; // size = 0x9140 (at least)

// The fight's constants, as far as the C reads them.
typedef struct Boss02Regs {
    /* 0x000 */ char unk_000[0x138];
    /* 0x138 */ f32 unk_138;
} Boss02Regs; // size = 0x13C (at least)

extern Boss02Regs D_0065EBC0; // 0x65EBC0

// 0x34664C: starts an animation by its index, or the one FUN_002d376c picks when it is negative.
void FUN_0034664c(Boss02* self, PlayState* play, s32 index, s32 loop, f32 arg4, f32 morphFrames);
// 0x2D376C: starts animation 4 or 5, by half the distance FUN_003e29a0 gives beyond a constant.
void FUN_002d376c(Boss02* self, PlayState* play, f32 morphFrames);
f32 FUN_003e29a0(Boss02* self, PlayState* play);  // 0x3E29A0
void FUN_0026ea9c(Boss02* self, PlayState* play); // 0x26EA9C

#ifdef __cplusplus
}
#endif

#endif
