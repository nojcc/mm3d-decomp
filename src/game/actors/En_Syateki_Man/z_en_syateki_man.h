// The Shooting Gallery Man. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Syateki_Man/z_en_syateki_man.h, as far as the code in this repository reads it.
#ifndef MM3D_Z_EN_SYATEKI_MAN_H
#define MM3D_Z_EN_SYATEKI_MAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SG_GAME_STATE_NONE 0
#define SG_GAME_STATE_RUNNING 1 // the shooting game is in progress
#define SG_GAME_STATE_ONE_MORE_GAME 4
#define SG_GAME_STATE_GIVING_BONUS 5
#define SG_GAME_STATE_ENDED 6

#define SG_BONUS_POINTS_PER_SECOND 10
#define SG_SWAMP_PERFECT_SCORE_WITHOUT_BONUS 2120
#define SG_SWAMP_HEART_PIECE_SCORE (SG_SWAMP_PERFECT_SCORE_WITHOUT_BONUS + (6 * SG_BONUS_POINTS_PER_SECOND))

#define WEEKEVENTREG_RECEIVED_SWAMP_SHOOTING_GALLERY_HEART_PIECE PACK_WEEKEVENTREG_FLAG(32, 0x02)
#define WEEKEVENTREG_RECEIVED_TOWN_SHOOTING_GALLERY_HEART_PIECE PACK_WEEKEVENTREG_FLAG(32, 0x04)
#define WEEKEVENTREG_RECEIVED_SWAMP_SHOOTING_GALLERY_QUIVER_UPGRADE PACK_WEEKEVENTREG_FLAG(59, 0x10)

#define SG_PATH_TYPE_GUAY 0

struct PlayState;

typedef void (*EnSyatekiManActionFunc)(struct EnSyatekiMan*, struct PlayState*);

typedef struct EnSyatekiMan {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8C];
    /* 0x284 */ EnSyatekiManActionFunc actionFunc;
    /* 0x288 */ Path* path;
    /* 0x28C */ s32 octorokFlags;
    /* 0x290 */ char unk_290[0x822];
    /* 0xAB2 */ s16 shootingGameState;
    /* 0xAB4 */ union {
        s16 guayAppearTimer;
        s16 octorokState;
    };
    /* 0xAB6 */ s16 lastHitOctorokType; // mm's
    /* 0xAB8 */ s16 talkWaitTimer;
    /* 0xABA */ s16 dekuScrubFlags;
    /* 0xABC */ s16 guayFlags;
    /* 0xABE */ s16 wolfosFlags;
    /* 0xAC0 */ char unk_AC0[0x6];
    /* 0xAC6 */ s16 flagsIndex; // mm's
    /* 0xAC8 */ s16 score;
    /* 0xACA */ char unk_ACA[0x2];
    /* 0xACC */ s16 prevTextId;
    /* 0xACE */ u8 unk_ACE; // MM3D's: set with the town's heart piece except on day 3 (0x3E51BC); 0x48FBFC then keeps
                            // the kickout flags (0x48FC80), and EnSyatekiMan_Town_Idle clears them (0x4428C8)
} EnSyatekiMan;

// The Octoroks' state in the Town Shooting Gallery. MM3D's SG_OCTO_STATE_INITIAL is mm's 70 times 1.5 (20 to 30
// frames a second), as EnSyatekiOkuta_Float compares it; mm's other values are not checked against MM3D.
typedef enum ShootingGalleryOctorokState {
    /* 105 */ SG_OCTO_STATE_INITIAL = 105 // mm's 70
} ShootingGalleryOctorokState;

void EnSyatekiMan_Swamp_GiveReward(struct EnSyatekiMan* self, struct PlayState* play);      // 0x4914B0
void EnSyatekiMan_Swamp_SetupGiveReward(struct EnSyatekiMan* self, struct PlayState* play); // 0x3EA26C
void EnSyatekiMan_Swamp_Talk(struct EnSyatekiMan* self, struct PlayState* play);            // 0x30DDF4
void EnSyatekiMan_SetupIdle(struct EnSyatekiMan* self, struct PlayState* play);             // 0x4448EC
void EnSyatekiMan_Swamp_Idle(struct EnSyatekiMan* self, struct PlayState* play);            // 0x444C88
void EnSyatekiMan_Town_SetupGiveReward(struct EnSyatekiMan* self, struct PlayState* play);  // 0x3E4FF8
void EnSyatekiMan_Town_Idle(struct EnSyatekiMan* self, struct PlayState* play);             // 0x44289C
void EnSyatekiMan_Town_EndGame(struct EnSyatekiMan* self, struct PlayState* play);          // 0x413380
void FUN_004cd03c(Actor* thisx, PlayState* play);                     // 0x4CD03C, where mm sets EnSyatekiMan_Draw
void FUN_0048fbfc(struct EnSyatekiMan* self, struct PlayState* play); // 0x48FBFC, mm's EnSyatekiMan_Town_GiveReward
void FUN_002f5b90(struct EnSyatekiMan* self, struct PlayState* play); // 0x2F5B90, where mm sets EnSyatekiMan_Town_Talk

#ifdef __cplusplus
}
#endif

#endif
