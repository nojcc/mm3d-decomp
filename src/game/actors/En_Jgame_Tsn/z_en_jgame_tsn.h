// The jumping game's fisherman. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Jgame_Tsn/z_en_jgame_tsn.h, as far as EnJgameTsn_GiveReward reads it.
#ifndef MM3D_Z_EN_JGAME_TSN_H
#define MM3D_Z_EN_JGAME_TSN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnJgameTsn;

typedef void (*EnJgameTsnActionFunc)(struct EnJgameTsn*, PlayState*);

typedef struct EnJgameTsnIslandBounds {
    /* 0x0 */ Vec3s* points;
    /* 0x4 */ s32 count;
} EnJgameTsnIslandBounds;

typedef struct EnJgameTsn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ EnJgameTsnActionFunc actionFunc;
    /* 0x2E0 */ char unk_2E0[0x44];
    /* 0x324 */ s32 eyeIndex;
    /* 0x328 */ char unk_328[0x870];
    /* 0xB98 */ Vec3s headRot;
    /* 0xB9E */ Vec3s torsoRot;
    /* 0xBA4 */ char unk_BA4[0x2];
    /* 0xBA6 */ s16 blinkTimer;
    /* 0xBA8 */ char unk_BA8[0x8];
    /* 0xBB0 */ s16 textId;
} EnJgameTsn;

extern AnimationInfo sEnJgameTsnAnimationInfo[]; // 0x67ADD4

void EnJgameTsn_GiveReward(EnJgameTsn* self, PlayState* play);   // 0x45A714
void EnJgameTsn_ExplainRules(EnJgameTsn* self, PlayState* play); // 0x4CB134
void EnJgameTsn_SetupTalk(EnJgameTsn* self);                     // 0x4CB1A0
void EnJgameTsn_AfterReward(EnJgameTsn* self, PlayState* play);  // 0x4CB0C4
void FUN_00429130(EnJgameTsn* self, PlayState* play);            // 0x429130, mm's EnJgameTsn_Talk

#ifdef __cplusplus
}
#endif

#endif
