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

typedef struct EnJgameTsn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xE4];
    /* 0x2DC */ EnJgameTsnActionFunc actionFunc;
    /* 0x2E0 */ char unk_2E0[0x8D0];
    /* 0xBB0 */ s16 textId;
} EnJgameTsn;

void EnJgameTsn_GiveReward(EnJgameTsn* self, PlayState* play);   // 0x45A714
void EnJgameTsn_ExplainRules(EnJgameTsn* self, PlayState* play); // 0x4CB134
void EnJgameTsn_SetupTalk(EnJgameTsn* self);                     // 0x4CB1A0
void EnJgameTsn_AfterReward(EnJgameTsn* self, PlayState* play);  // 0x4CB0C4
void FUN_00429130(EnJgameTsn* self, PlayState* play);            // 0x429130, mm's EnJgameTsn_Talk

#ifdef __cplusplus
}
#endif

#endif
