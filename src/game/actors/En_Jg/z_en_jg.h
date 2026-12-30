// The Goron Elder. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Jg/z_en_jg.h, as far as
// it is used.
#ifndef MM3D_Z_EN_JG_H
#define MM3D_Z_EN_JG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnJg;

typedef void (*EnJgActionFunc)(struct EnJg*, PlayState*);

#define GORON_ELDER_LIMB_MAX 29

#define GORON_ELDER_IDLE_ANIM 14 // mm's gGoronElderIdleAnim, an index

#define EN_JG_IS_IN_GORON_SHRINE(thisx) ((thisx)->params & 0x1)
#define EN_JG_GET_PATH_INDEX(thisx) (((thisx)->params & 0xFC00) >> 10)

#define EN_JG_PATH_INDEX_NONE 0x3F

#define EN_JG_ANIM_IDLE 0
#define EN_JG_ANIM_WALK 1
#define EN_JG_ANIM_WAVING 2
#define EN_JG_ANIM_SHAKING_HEAD 3
#define EN_JG_ANIM_SURPRISE_START 4
#define EN_JG_ANIM_SURPRISE_LOOP 5
#define EN_JG_ANIM_ANGRY 6
#define EN_JG_ANIM_FROZEN_START 7
#define EN_JG_ANIM_FROZEN_LOOP 8

#define EN_JG_ACTION_FIRST_THAW 0
#define EN_JG_ACTION_SPAWNING 1
#define EN_JG_ACTION_FROZEN_OR_NON_FIRST_THAW 2
#define EN_JG_ACTION_LULLABY_INTRO_CS 3

typedef struct EnJg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Actor* shrineGoron; // mm's shrineGoron
    /* 0x1FC */ Actor* icePoly;
    /* 0x200 */ ColliderCylinder collider;
    /* 0x258 */ SkelAnime skelAnime;
    /* 0x2E4 */ SkelJoint jointTable[GORON_ELDER_LIMB_MAX];
    /* 0x8C8 */ SkelJoint morphTable[GORON_ELDER_LIMB_MAX];
    /* 0xEAC */ EnJgActionFunc actionFunc;
    /* 0xEB0 */ Path* path;
    /* 0xEB4 */ char unk_EB4[0x8];
    /* 0xEBC */ Vec3s headRot;
    /* 0xEC2 */ Vec3s torsoRot;
    /* 0xEC8 */ char unk_EC8[0x2];
    /* 0xECA */ s16 animIndex;
    /* 0xECC */ s16 action;
    /* 0xECE */ s16 freezeTimer;
    /* 0xED0 */ Vec3f breathPos;
    /* 0xEDC */ Vec3f breathVelocity;
    /* 0xEE8 */ Vec3f breathAccel;
    /* 0xEF4 */ s16 csId;
    /* 0xEF6 */ char unk_EF6[0x2];
    /* 0xEF8 */ u16 flags;
    /* 0xEFA */ u16 textId;
    /* 0xEFC */ s8 focusedShrineGoronParam;
} EnJg;

#define FLAG_SHRINE_GORON_ARMS_RAISED (1 << 0)
#define FLAG_LOOKING_AT_PLAYER (1 << 2)

extern ColliderCylinderInit sEnJgCylinderInit;      // 0x0067AC40, mm's sCylinderInit
extern CollisionCheckInfoInit2 sEnJgColChkInfoInit; // 0x0067AC78, mm's sColChkInfoInit
extern AnimationInfoS sEnJgAnimationInfo[];         // 0x0067AC84, mm's sAnimationInfo
extern DamageTable sEnJgDamageTable;                // 0x0079AA58, mm's sDamageTable
extern Vec3f sEnJgSfxPos;                           // 0x0079AA78, mm's sSfxPos

void EnJg_SetupGoronShrineCheer(EnJg* self);                       // 0x334500
void EnJg_GoronShrineCheer(EnJg* self, PlayState* play);           // 0x266820
s32 EnJg_GetNextTextId(EnJg* self);                                // 0x3B076C
void EnJg_GoronShrineIdle(EnJg* self, PlayState* play);            // 0x2669EC
void EnJg_GoronShrineTalk(EnJg* self, PlayState* play);            // 0x266950
void FUN_00322794(EnJg* self, PlayState* play);                    // 0x322794 mm's EnJg_TeachLullabyIntro
void EnJg_LullabyIntroCutsceneAction(EnJg* self, PlayState* play); // 0x360C44
void EnJg_Freeze(EnJg* self, PlayState* play);                     // 0x2983E8
void EnJg_FrozenIdle(EnJg* self, PlayState* play);                 // 0x39C398
void FUN_0039c330(EnJg* self, PlayState* play);                    // 0x39C330
void EnJg_Update(Actor* thisx, PlayState* play);                   // 0x360AD4
void EnJg_AlternateTalkOrWalkInPlace(EnJg* self, PlayState* play); // 0x244268
void EnJg_Walk(EnJg* self, PlayState* play);                       // 0x3227F4
void EnJg_SetupWalk(EnJg* self, PlayState* play);                  // 0x2E0AF4
void EnJg_Idle(EnJg* self, PlayState* play);                       // 0x246178
void EnJg_CheckIfTalkingToPlayerAndHandleFreezeTimer(EnJg* self, PlayState* play); // 0x24617C
void EnJg_SetupTalk(EnJg* self, PlayState* play);                                  // 0x322A4C
void FUN_00244090(EnJg* self, PlayState* play);                                    // 0x244090, mm's EnJg_Talk
void FUN_002e0ad0(Actor* thisx, PlayState* play);                                  // 0x2E0AD0, mm's EnJg_Destroy
void EnJg_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);        // 0x2BC78C

// 11 off. 0xDAE is loaded into r7 and 0xDB6 (0xDAE + 8) into r9; the game has those registers the other way,
// so the move of the chosen text id into the stored register sits on the other return.
static inline s32 EnJg_GetStartingConversationTextId(EnJg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!EN_JG_IS_IN_GORON_SHRINE(&self->actor)) {
        if (player->transformation == PLAYER_FORM_GORON) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_24_10) || CHECK_QUEST_ITEM(QUEST_SONG_LULLABY) ||
                CHECK_QUEST_ITEM(QUEST_SONG_LULLABY_INTRO)) {
                // The player has already talked as a Goron at least once.
                return 0xDBC; // Following me won't do you any good
            }

            // The player has never talked as a Goron.
            return 0xDB6; // "Hunh???"
        }

        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_24_20)) {
            // The player has already talked as a non-Goron at least once.
            return 0xDB5; // This is our problem (repeat)
        }

        // The player has never talked as a non-Goron.
        return 0xDAE; // Do you have business with the Elder?
    }

    if (player->transformation == PLAYER_FORM_GORON) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_77_80)) {
            // The player has heard the Goron Shrine cheer as a Goron at least once.
            return 0xDDE; // Come back after entering the race
        }

        // The player has never heard the Goron Shrine cheer as a Goron.
        return 0xDCD; // I've been waiting impatiently for you
    }

    // The player is talking to the elder in Goron Shrine as a non-Goron.
    return 0xDCB; // Welcome to spring
}

#ifdef __cplusplus
}
#endif

#endif
