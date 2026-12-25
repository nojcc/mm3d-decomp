// Twinmold, the boss of Stone Tower Temple. mm's struct is in zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Boss_02/z_boss_02.h. MM3D's fight is its own, so the fields the functions in this directory
// read have no counterpart there but the skeleton; their offsets are MM3D's.
#ifndef MM3D_Z_BOSS_02_H
#define MM3D_Z_BOSS_02_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Boss02 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x4B88];
    /* 0x4D80 */ SkelAnime skelAnime;
    /* 0x4E0C */ char unk_4E0C[0x42DC];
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
f32 FUN_003e29a0(Boss02* self, PlayState* play); // 0x3E29A0

#ifdef __cplusplus
}
#endif

#endif
