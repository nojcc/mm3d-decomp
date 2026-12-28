// Gyorg. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Boss_03/z_boss_03.h, as far as the
// functions that include it read it.
#ifndef MM3D_Z_BOSS_03_H
#define MM3D_Z_BOSS_03_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct Boss03;

typedef void (*Boss03ActionFunc)(struct Boss03*, PlayState*);

// MM3D's offsets.
typedef struct Boss03 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Boss03ActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x81C];
    /* 0xA18 */ u8 unk_A18;
    /* 0xA19 */ char unk_A19[0x2];
    /* 0xA1B */ s8 numSpawnedSmallFish;
} Boss03;

void FUN_00276bfc(Boss03* self, PlayState* play); // 0x276BFC: a cutscene of MM3D's
bool FUN_0031a1d8(Boss03* self);                  // 0x31A1D8
bool FUN_0031a1f4(Boss03* self);                  // 0x31A1F4
void FUN_005667f4(Boss03* self, PlayState* play); // 0x5667F4, not written yet

#ifdef __cplusplus
}
#endif

#endif
