// A Deku scrub who lifts the player. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Lift_Nuts/z_en_lift_nuts.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_LIFT_NUTS_H
#define MM3D_Z_EN_LIFT_NUTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnLiftNuts;

typedef void (*EnLiftNutsActionFunc)(struct EnLiftNuts*, PlayState*);

typedef struct EnLiftNuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ EnLiftNutsActionFunc actionFunc;
    /* 0x2E0 */ Vec3f waypointPos;
    /* 0x2EC */ char unk_2EC[0x8];
    /* 0x2F4 */ s16* minigameScore; // shared with EnGamelupy
    /* 0x2F8 */ char unk_2F8[0xB0C];
    /* 0xE04 */ s16 textId;
    /* 0xE06 */ char unk_E06[0x6];
    /* 0xE0C */ s16 timer;
} EnLiftNuts;

#define ENLIFTNUTS_MINIGAME_STATE_RUNNING 2

#define WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_1 PACK_WEEKEVENTREG_FLAG(14, 0x10)
#define WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_2 PACK_WEEKEVENTREG_FLAG(14, 0x20)
#define WEEKEVENTREG_RECEIVED_DEKU_PLAYGROUND_HEART_PIECE PACK_WEEKEVENTREG_FLAG(14, 0x80)

void FUN_0045ac50(EnLiftNuts* self, PlayState* play);                  // 0x45AC50, mm's EnLiftNuts_EndGame
void FUN_004cb670(EnLiftNuts* self, PlayState* play);                  // 0x4CB670
void EnLiftNuts_Hide(EnLiftNuts* self, PlayState* play);               // 0x45AFA0
void EnLiftNuts_SpawnDust(EnLiftNuts* self, PlayState* play);          // 0x47F898
void EnLiftNuts_SetupIdle(EnLiftNuts* self, PlayState* play);          // 0x4EA6E0
void EnLiftNuts_Move(EnLiftNuts* self, PlayState* play);               // 0x39DEC0
void EnLiftNuts_MovePlayerToActor(EnLiftNuts* self, PlayState* play);  // 0x50C6C4
void EnLiftNuts_RunGame(EnLiftNuts* self, PlayState* play);            // 0x39DCC8
void EnLiftNuts_StartGame(EnLiftNuts* self, PlayState* play);          // 0x4F9F04
void EnLiftNuts_GiveReward(EnLiftNuts* self, PlayState* play);         // 0x45ADA8
void EnLiftNuts_ResumeConversation(EnLiftNuts* self, PlayState* play); // 0x4CB408

#ifdef __cplusplus
}
#endif

#endif
