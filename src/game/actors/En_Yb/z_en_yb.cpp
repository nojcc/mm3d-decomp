/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Yb/z_en_yb.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnYb_UpdateAnimation
 * only updates the skeleton (mm uses PlayerAnimation_Update while animIndex is above 0), and EnYb_ReceiveMask queues
 * three Bombers' Notebook events (62, 80 and 15, with GI_MASK_KAMARO) once the mask is given, which mm does later.
 * EnYb_UpdateAnimation and EnYb_EnableProximityMusic are static: MM3D inlines them.
 * EnYb_Talk has no Player_GetMask(play) == PLAYER_MASK_KAMARO test: MM3D goes straight to the mask's inventory
 * slot. EnYb_ReceiveMask is defined after EnYb_Talk so that armcc inlines it there, as the game does.
 * EnYb_Update (NON_MATCHING) adds MM3D's Tatl line: when unk_A50 is set, the ocarina has ended and no cutscene runs,
 * it sets Player's tatlTextId (0xE44F) and its cutscene byte (CS_ID_GLOBAL_TALK if unset), then clears unk_A50; MM3D's
 * CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0 and 1).
 * FUN_002e9648 is mm's EnYb_Destroy, the destroy slot of the profile at 0x6876B8; MM3D also frees the skeleton
 * (FUN_001fd148, 0x2E966C).
 */
#include "game/actors/En_Yb/z_en_yb.h"

extern "C" {

void FUN_002e9648(Actor* thisx, PlayState* play) {
    EnYb* self = (EnYb*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

#ifdef NON_MATCHING
// 2 words off: this + 0x800 for shadowPos.y is formed in r1 where the game keeps this + 0xA00 in r0. MM3D compares
// the floor's height above the old position.
void EnYb_ActorShadowFunc(Actor* thisx, Lights* mapper, PlayState* play) {
    Vec3f oldPos;
    EnYb* self = (EnYb*)thisx;

    if (self->alpha > 0) {
        if (self->animIndex == 2) {
            f32 tempScale = (((27.0f - self->shadowPos.y) + self->actor.world.pos.y) * ((1 / 2.25f) * 0.001f)) + 0.01f;
            self->actor.scale.x = tempScale;
        }
        Math_Vec3f_Copy(&oldPos, &self->actor.world.pos);
        Math_Vec3f_Copy(&self->actor.world.pos, &self->shadowPos);
        func_800B4AEC(play, &self->actor, 50.0f);

        if (self->actor.floorHeight > oldPos.y) {
            self->actor.world.pos.y = self->actor.floorHeight;
        } else {
            self->actor.world.pos.y = oldPos.y;
        }

        ActorShadow_DrawCircle(&self->actor, mapper, play);
        Math_Vec3f_Copy(&self->actor.world.pos, &oldPos);
        self->actor.scale.x = 0.01f;
    }
}
#endif

static void EnYb_UpdateAnimation(EnYb* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
}

static void EnYb_EnableProximityMusic(EnYb* self) {
    Actor_PlaySeq_FlaggedKamaroDance(&self->actor);
}

static void func_80BFA2FC(PlayState* play) {
    if (func_001F3D5C(ITEM_MASK_KAMARO) == ITEM_MASK_KAMARO) {
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_KAMAROS_MASK, -1);
        Message_BombersNotebookQueueEvent(play, 0x50, -1);
    }
    Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_KAMARO, -1);
}

void EnYb_SetupLeaving(EnYb* self, PlayState* play) {
    EnYb_UpdateAnimation(self, play);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = EnYb_Talk;
        // I am counting on you
        Message_StartTextbox(play, 0x147D, &self->actor);
        func_80BFA2FC(play);
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
    EnYb_EnableProximityMusic(self);
}

void EnYb_Talk(EnYb* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x1000, 0x200);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    EnYb_UpdateAnimation(self, play);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x147D: // I am counting on you
                Message_CloseTextbox(play);
                self->actionFunc = EnYb_Disappear;
                SET_WEEKEVENTREG(WEEKEVENTREG_82_04);
                break;

            case 0x147C: // Spread my dance across the world
                if (func_001F3D5C(ITEM_MASK_KAMARO) == ITEM_MASK_KAMARO) {
                    Message_ContinueTextbox(play, 0x147D); // I am counting on you
                    func_80BFA2FC(play);

                } else {
                    Message_CloseTextbox(play);
                    self->actionFunc = EnYb_ReceiveMask;
                    EnYb_ReceiveMask(self, play);
                }
                break;

            default:
                Message_CloseTextbox(play);
                self->actionFunc = EnYb_Idle;
                break;
        }
    }
    EnYb_EnableProximityMusic(self);
}

void EnYb_ReceiveMask(EnYb* self, PlayState* play) {
    EnYb_UpdateAnimation(self, play);
    // Player is parent: receiving the Kamaro mask
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actionFunc = EnYb_SetupLeaving;
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_KAMAROS_MASK, GI_MASK_KAMARO);
        Message_BombersNotebookQueueEvent(play, 80, GI_MASK_KAMARO);
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_KAMARO, GI_MASK_KAMARO);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MASK_KAMARO, 10000.0f, 100.0f);
    }
    EnYb_EnableProximityMusic(self);
}

#ifdef NON_MATCHING
// 26 words off, registers only: the game keeps play in r6 and the collider in r5 and takes this + 0xA00 (for the
// cutscene ids) before the unk_A50 test; armcc swaps r5 and r6 and takes the base after the Tatl block.
void EnYb_Update(EnYb* self, PlayState* play) {
    if (CHECK_FLAG_ALL(self->actor.flags, ACTOR_FLAG_ATTENTION_ENABLED)) {
        Collider_UpdateCylinder(&self->actor, &self->collider);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
    if (CHECK_FLAG_ALL(self->actor.flags, ACTOR_FLAG_ATTENTION_ENABLED)) {
        Actor_MoveWithGravity(&self->actor);
        Actor_UpdateBgCheckInfo(play, &self->actor, 40.0f, 25.0f, 40.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);
    }

    self->actionFunc(self, play);

    if (self->unk_A50 && (play->msgCtx.ocarinaMode == OCARINA_MODE_END) &&
        (CutsceneManager_GetCurrentCsId() == CS_ID_NONE)) {
        Player* player = GET_PLAYER(play);

        if (player->unk_11DCE == 0) {
            player->unk_11DCE = CS_ID_GLOBAL_TALK;
        }
        player->tatlTextId = -0x1BB1;
        self->unk_A50 = false;
    }

    if ((self->csIdIndex != -1) && (CutsceneManager_GetCurrentCsId() != self->csIdList[self->csIdIndex])) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            CutsceneManager_Queue(self->csIdList[self->csIdIndex], 1);
        } else if (CutsceneManager_IsNext(self->csIdList[self->csIdIndex], 0)) {
            if (self->csIdIndex == 0) {
                CutsceneManager_StartWithPlayerCs(self->csIdList[self->csIdIndex], &self->actor);
            }
        } else {
            CutsceneManager_Queue(self->csIdList[self->csIdIndex], 1);
        }
    }
}
#endif
}
