// Gyorg. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_Boss_03/z_boss_03.h, as far as the
// functions that include it read it.
#ifndef MM3D_Z_BOSS_03_H
#define MM3D_Z_BOSS_03_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENWATEREFFECT_TYPE_GYORG_SHOCKWAVE 0x30C

struct Boss03;

typedef void (*Boss03ActionFunc)(struct Boss03*, PlayState*);

// MM3D's offsets.
typedef struct Boss03 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Boss03ActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ SkelAnime skelAnime; // mm's name
    /* 0x28C */ char unk_28C[0x784];
    /* 0xA10 */ s16 unk_A10; // MM3D's: a timer
    /* 0xA12 */ char unk_A12[0x6];
    /* 0xA18 */ u8 unk_A18;
    /* 0xA19 */ u8 unk_A19;
    /* 0xA1A */ char unk_A1A[0x1];
    /* 0xA1B */ s8 numSpawnedSmallFish;
    /* 0xA1C */ char unk_A1C[0x1];
    /* 0xA1D */ u8 unk_A1D;
    /* 0xA1E */ char unk_A1E[0x2];
    /* 0xA20 */ f32 waterHeight;
    /* 0xA24 */ char unk_A24[0x8];
    /* 0xA2C */ Vec3f unk_A2C; // mm's unk_268
    /* 0xA38 */ char unk_A38[0x40];
    /* 0xA78 */ Vec3f unk_A78; // MM3D's: where the small fish are spawned
    /* 0xA84 */ char unk_A84[0x431];
    /* 0xEB5 */ u8 unk_EB5;
    /* 0xEB6 */ char unk_EB6[0x56];
    /* 0xF0C */ DynaPolyActor* unk_F0C; // its bgId is compared with the player's floorBgId
} Boss03;

void FUN_002a731c(Boss03* self, PlayState* play);                                   // 0x2A731C
void FUN_002a8bc4(Boss03* self, PlayState* play);                                   // 0x2A8BC4
void FUN_00276bfc(Boss03* self, PlayState* play);                                   // 0x276BFC: a cutscene of MM3D's
bool FUN_0031a1d8(Boss03* self);                                                    // 0x31A1D8
bool FUN_0031a1f4(Boss03* self);                                                    // 0x31A1F4
void FUN_005667f4(Boss03* self, PlayState* play);                                   // 0x5667F4, not written yet
void FUN_0028a2f0(Boss03* self, s32 arg1);                                          // 0x28A2F0
void FUN_003ee464(Boss03* self, s16 rotX, s16 rotY, s16 scale, f32 arg4, s32 arg5); // 0x3EE464
void FUN_004f6d58(Vec3f* pos, u32 sfxId);                                           // 0x4F6D58
void FUN_00548bec(Boss03* self, s32 animIndex);                                     // 0x548BEC
void FUN_0055b398(Boss03* self, PlayState* play);                                   // 0x55B398

#ifdef __cplusplus
}
#endif

#endif
