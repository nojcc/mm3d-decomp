// The Bio Deku Baba's parts. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Boss_05/z_boss_05.h, as far as it is used, at MM3D's offsets.
#ifndef MM3D_Z_BOSS_05_H
#define MM3D_Z_BOSS_05_H

#include "global.h"

typedef enum BioDekuBabaFragmentState {
    /* 0 */ BIO_BABA_FRAGMENT_STATE_SPAWNED,
    /* 1 */ BIO_BABA_FRAGMENT_STATE_UNDERWATER,
    /* 2 */ BIO_BABA_FRAGMENT_STATE_ABOVE_WATER,
    /* 3 */ BIO_BABA_FRAGMENT_STATE_FLYING_THROUGH_AIR
} BioDekuBabaFragmentState;

struct Boss05;

typedef void (*Boss05ActionFunc)(struct Boss05* self, PlayState* play);

typedef struct Boss05 {
    /* 0x0000 */ DynaPolyActor dyna;
    /* 0x020C */ u8 fragmentState;
    /* 0x020D */ char unk_020D[0x5];
    /* 0x0212 */ s16 timers[3]; // [0] is mm's TIMER_CURRENT_ACTION
    /* 0x0218 */ char unk_0218[0x8];
    /* 0x0220 */ Boss05ActionFunc actionFunc;
    /* 0x0224 */ char unk_0224[0x548];
    /* 0x076C */ Vec3f fragmentPos;
    /* 0x0778 */ char unk_0778[0x1C];
    /* 0x0794 */ Vec3f walkTargetPos;
    /* 0x07A0 */ f32 walkAngularVelocityY;
    /* 0x07A4 */ char unk_07A4[0x4];
    /* 0x07A8 */ f32 unk_07A8;
    /* 0x07AC */ f32 unk_07AC;
    /* 0x07B0 */ char unk_07B0[0x70];
    /* 0x0820 */ SkelAnime skelAnime;
    /* 0x08AC */ char unk_08AC[0x7B8];
    /* 0x1064 */ f32 animEndFrame;
    /* 0x1068 */ Vec3s fragmentAngularVelocity;
} Boss05;

extern "C" {
void FUN_002aa398(Boss05* self, PlayState* play); // 0x2AA398, mm's Boss05_Fragment_Move
void FUN_00380c4c(Boss05* self, PlayState* play); // 0x380C4C, mm's Boss05_WalkingHead_Charge
void FUN_002aa2b4(Boss05* self, PlayState* play); // 0x2AA2B4, mm's Boss05_WalkingHead_Attack
void FUN_00281edc(Boss05* self, PlayState* play); // 0x281EDC, mm's Boss05_WalkingHead_Walk
void FUN_00380d54(Boss05* self, PlayState* play); // 0x380D54, mm's Boss05_WalkingHead_SetupIdle
void FUN_002aa2fc(Boss05* self, PlayState* play); // 0x2AA2FC, mm's Boss05_WalkingHead_SpottedPlayer
}

#endif
