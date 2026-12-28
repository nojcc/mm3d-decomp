/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jg/z_en_jg.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d; EnJg_GoronShrineIdle inlines
 * EnJg_GetStartingConversationTextId, static here. EnJg_GetNextTextId and EnJg_SetupGoronShrineCheer queue the
 * cutscene with MM3D's second argument, 1.
 * EnJg_Init builds the skeleton from the object's archive (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex and
 * FUN_004c3b88) where mm calls SkelAnime_InitFlex, sets bit 3 of the actor's unk_020[0], gets the path with
 * FUN_00333eb4 (mm's SubS_GetPathByIndex), freezes for 1500 frames (mm's 1000), and in Mountain Village sets the action
 * function before the text id and changes the animation last (mm: text id, animation, action function).
 * FUN_002e0ad0 is mm's EnJg_Destroy, the destroy slot of the profile at 0x67AC10; MM3D also frees the skeleton
 * (FUN_001fd148, 0x2E0AF0).
 */
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

#define FLAG_LOOKING_AT_PLAYER (1 << 2)

static s32 EnJg_GetStartingConversationTextId(EnJg* self, PlayState* play) {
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

void EnJg_GoronShrineIdle(EnJg* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->flags |= FLAG_LOOKING_AT_PLAYER;
        Message_StartTextbox(play, self->textId, &self->actor);
        self->actionFunc = EnJg_GoronShrineTalk;
    } else if ((self->actor.xzDistToPlayer < 100.0f) || self->actor.isLockedOn) {
        Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
        self->textId = EnJg_GetStartingConversationTextId(self, play);
    }
}

s32 EnJg_GetNextTextId(EnJg* self) {
    switch (self->textId) {
        case 0xDAC:       // What was I doing?
            return 0xDAD; // I must hurry!

        case 0xDAE:       // Do you have business with the Elder?
            return 0xDB0; // It's this cold snap

        case 0xDB0:       // It's this cold snap
            return 0xDB3; // As Elder, I must do something

        case 0xDB3:       // As Elder, I must do something
            return 0xDB4; // This is our problem (first)

        case 0xDB6:       // "Hunh???"
            return 0xDB7; // You're Darmani!

        case 0xDB7:       // You're Darmani!
            return 0xDBA; // I've been made a fool of!

        case 0xDBA:       // I've been made a fool of!
            return 0xDBB; // If I can see past the illusion, you'll vanish

        case 0xDBB:       // If I can see past the illusion, you'll vanish
        case 0xDBC:       // Following me won't do you any good
            return 0xDC6; // I am counting on you

        case 0xDCB:       // Welcome to spring
            return 0xDCC; // We're holding the Goron Races

        case 0xDDE:       // Come back after entering the race
            return 0xDDF; // My son is waiting for you

        case 0xDDF:       // My son is waiting for you
            return 0xDE0; // Go beyond Twin Islands Cave

        case 0xDCD:       // I've been waiting impatiently for you
            return 0xDCE; // I heard you sealed the blizzard

        case 0xDCE:       // I heard you sealed the blizzard
            return 0xDCF; // Spring has come thanks to you

        case 0xDCF: // Spring has come thanks to you
            self->focusedShrineGoronParam = 3;
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            }
            CutsceneManager_Queue(self->csId, 1);
            self->actionFunc = EnJg_GoronShrineCheer;
            return 0xDD0; // The greatest Goron hero of all?

        case 0xDD0: // The greatest Goron hero of all?
            EnJg_SetupGoronShrineCheer(self);
            return 0xDD1; // "Darmani!"

        case 0xDD1: // "Darmani!"
            switch (self->focusedShrineGoronParam) {
                case 3:
                    self->focusedShrineGoronParam = 4;
                    EnJg_SetupGoronShrineCheer(self);
                    return 0xDD2; // The immortal Goron?

                case 4:
                    self->focusedShrineGoronParam = 5;
                    EnJg_SetupGoronShrineCheer(self);
                    return 0xDD3; // The star we wish upon?

                case 5:
                    self->focusedShrineGoronParam = 6;
                    EnJg_SetupGoronShrineCheer(self);
                    return 0xDD4; // "Darmani, greatest of Gorons!"

                default:
                    return 0xDD4; // "Darmani, greatest of Gorons!"
            }
            break;

        case 0xDD2: // The immortal Goron?
            EnJg_SetupGoronShrineCheer(self);
            return 0xDD1; // "Darmani!"

        case 0xDD3: // The star we wish upon?
            EnJg_SetupGoronShrineCheer(self);
            return 0xDD1; // "Darmani!"

        case 0xDD4: // "Darmani, greatest of Gorons!"
            EnJg_SetupGoronShrineCheer(self);
            return 0xDD5; // "Greatest of Gorons!"

        case 0xDD5: // "Greatest of Gorons!"
            self->focusedShrineGoronParam = 7;
            EnJg_SetupGoronShrineCheer(self);
            return 0xDD6; // Darmani, greatest in the world!

        case 0xDD6: // Darmani, greatest in the world!
            EnJg_SetupGoronShrineCheer(self);
            return 0xDD7; // "Greatest in the world!"

        case 0xDD7: // "Greatest in the world!"
            self->focusedShrineGoronParam = 10;
            EnJg_SetupGoronShrineCheer(self);
            self->flags &= ~FLAG_SHRINE_GORON_ARMS_RAISED;
            return 0xDD8; // My son went to see the races

        case 0xDD8:       // My son went to see the races
            return 0xDD9; // I yield to a younger one

        case 0xDD9:       // I yield to a younger one
            return 0xDDA; // A Goron who takes care of all

        case 0xDDA:       // A Goron who takes care of all
            return 0xDDB; // The chosen one, Darmani!

        case 0xDDB:       // The chosen one, Darmani!
            return 0xDDC; // Everyone would accept you

        case 0xDDC: // Everyone would accept you
            SET_WEEKEVENTREG(WEEKEVENTREG_77_80);
            return 0xDDD; // Think it over slowly

        default:
            return 0;
    }
}

void EnJg_SetupGoronShrineCheer(EnJg* self) {
    CutsceneManager_Stop(self->csId);
    if (self->focusedShrineGoronParam == 10) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            self->actionFunc = EnJg_GoronShrineTalk;
        } else {
            self->csId = CS_ID_GLOBAL_TALK;
        }
    } else {
        self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
    }

    CutsceneManager_Queue(self->csId, 1);
    self->actionFunc = EnJg_GoronShrineCheer;

    switch (self->textId) {
        case 0xDD0:
        case 0xDD2:
        case 0xDD3:
        case 0xDD4:
        case 0xDD6:
            self->flags |= FLAG_SHRINE_GORON_ARMS_RAISED;
            break;

        default:
            self->flags &= ~FLAG_SHRINE_GORON_ARMS_RAISED;
            break;
    }
}

void EnJg_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnJg* self = (EnJg*)thisx;
    ZARInfo* zarInfo;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 20.0f);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 GORON_ELDER_IDLE_ANIM, self->jointTable, self->morphTable, GORON_ELDER_LIMB_MAX);
    self->actor.unk_020[0] |= 8;

    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sEnJgCylinderInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, &sEnJgDamageTable, &sEnJgColChkInfoInit);

    Actor_SetScale(&self->actor, 0.01f);

    if (!EN_JG_IS_IN_GORON_SHRINE(&self->actor)) {
        if ((play->sceneNum == SCENE_SPOT00) && (gCommonData.sceneLayer == 7) && (play->csCtx.scriptIndex == 0)) {
            // This is the elder that appears in the cutscene for learning the full Goron Lullaby.
            self->animIndex = EN_JG_ANIM_IDLE;
            self->action = EN_JG_ACTION_LULLABY_INTRO_CS;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
            self->actionFunc = EnJg_LullabyIntroCutsceneAction;
        } else {
            // This is the elder that appears in Mountain Village or the Path to Goron Village in winter.
            self->path = FUN_00333eb4(play, EN_JG_GET_PATH_INDEX(&self->actor), EN_JG_PATH_INDEX_NONE);
            self->animIndex = EN_JG_ANIM_SURPRISE_START;
            self->action = EN_JG_ACTION_SPAWNING;
            self->freezeTimer = 1500;
            self->actionFunc = EnJg_Freeze;
            self->textId = 0xDAC; // What was I doing?
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
        }
    } else {
        // This is the elder that appears in Goron Shrine in spring.
        self->animIndex = EN_JG_ANIM_IDLE;
        self->csId = self->actor.csId;
        SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
        self->actionFunc = EnJg_GoronShrineIdle;
    }
}

void FUN_002e0ad0(Actor* thisx, PlayState* play) {
    EnJg* self = (EnJg*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
