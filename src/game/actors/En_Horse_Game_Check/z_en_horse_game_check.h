// The horse race's checkpoints and obstacles. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Horse_Game_Check/z_en_horse_game_check.h, as far as the functions in this directory read
// it.
#ifndef MM3D_Z_EN_HORSE_GAME_CHECK_H
#define MM3D_Z_EN_HORSE_GAME_CHECK_H

#include "global.h"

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
} EnHorseGameCheck;

#define ENHORSEGAMECHECK_FF_7 7
#define ENHORSEGAMECHECK_FF_8 8

extern InitChainEntry sEnHorseGameCheckInitChain[];         // 0x00679528
extern void (*D_808F9C34[])(EnHorseGameCheck*, PlayState*); // 0x00679558

s32 func_808F96E4(EnHorseGameCheck* self, PlayState* play); // 0x4B8158
s32 func_808F987C(EnHorseGameCheck* self, PlayState* play); // 0x39AB04

#ifdef __cplusplus
}
#endif

#endif
