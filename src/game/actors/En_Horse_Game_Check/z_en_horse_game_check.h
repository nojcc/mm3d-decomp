// The horse race's checkpoints and obstacles. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Horse_Game_Check/z_en_horse_game_check.h, as far as the functions in this directory read
// it.
#ifndef MM3D_Z_EN_HORSE_GAME_CHECK_H
#define MM3D_Z_EN_HORSE_GAME_CHECK_H

#include "global.h"
#include "unk_play_ccc4.h"

#ifdef __cplusplus
extern "C" {
#endif

// MM3D's offsets.
typedef struct EnHorseGameCheck {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ u8 unk_15C; // mm's names, after their offsets there; mm's s32
    /* 0x20D */ char unk_20D[0x3];
    /* 0x210 */ s32 unk_160;
    /* 0x214 */ void* model; // FUN_001f4fec's
    /* 0x218 */ s32 unk_164;
    /* 0x21C */ s32 unk_168;
    /* 0x220 */ Actor* horse1;
    /* 0x224 */ Actor* horse2;
    /* 0x228 */ s32 unk_174;
    /* 0x22C */ char unk_22C[0x4];
    /* 0x230 */ s32 unk_17C;
} EnHorseGameCheck;

#define GET_WEEKEVENTREG_HORSE_RACE_STATE (WEEKEVENTREG(92) & 7)
#define ENHORSE_PARAM_BANDIT 0x2000
#define ENHORSE_PARAMS(type, lower) ((type) | (lower))
#define ENHORSE_4 4
#define ENHORSE_5 5
#define CAM_SET_FREE0 10
#define MINIGAME_STATE_COUNTDOWN_SETUP_3 1

#define ENHORSEGAMECHECK_FF_7 7
#define ENHORSEGAMECHECK_FF_8 8

extern InitChainEntry sEnHorseGameCheckInitChain[];         // 0x00679528
extern void (*D_808F9C34[])(EnHorseGameCheck*, PlayState*); // 0x00679558

s32 func_808F96E4(EnHorseGameCheck* self, PlayState* play); // 0x4B8158
s32 func_808F987C(EnHorseGameCheck* self, PlayState* play); // 0x39AB04

extern const char D_00645F78[]; // ".../sources/original/z_en_horse_game_check.cpp"

#ifdef __cplusplus
}
#endif

#endif
