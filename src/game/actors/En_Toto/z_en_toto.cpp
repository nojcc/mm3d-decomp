/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Toto/z_en_toto.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and these MM3D differences:
 * - mm's msgCtx.choiceIndex is Message_GetChoiceIndex() (include/z3Dmessage.h);
 * - CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0 and 1);
 * - EnToto_SetupTalk_NextMessage's notebook event takes a third argument (-1).
 * EnToto_HandleTalk_Closing, EnToto_TurnTowardsPlayer, EnToto_HandleTalk_AfterChoice's call in
 * EnToto_SetupTalk_NextMessage and EnToto_RunTalkStateSetupFunc are inlined by MM3D; the tables are extern until their
 * data is placed. EnToto_HandleTalk_SoundCheck_WaitForPlayerToEnterSpotlight inlines EnToto_TurnTowardsPlayer,
 * EnToto_CheckIfPlayerInSpotlight (static) and EnToto_HandleTalk_StartCutscene, waits 15 frames in a wrong spotlight
 * (mm's 10; 30 fps), and adds a message test, `FUN_001df924(window) || window->textId != 0x1889`: after the right
 * spotlight's distance test, and around the wrong-spotlight loop (timer = 0 still runs when it fails).
 * EnToto_SoundCheck inlines EnToto_UpdateAnimation, EnToto_RunTalkStateHandlerFunc and EnToto_SetMainAction (static).
 * Its EnToto_UpdateAnimation reads the animation with FUN_00610858 (mm reads skelAnime.animation), loops animation 7
 * when the wave is the animation that ended (mm plays nothing), and reads the text id with Message_GetCurrentTextId;
 * it queues a notebook event of MM3D's own (BOMBERS_NOTEBOOK_EVENT_52) after the Circus Leader's Mask's, and the
 * notebook events take a third argument (-1). EnToto_SetupTalk_InitWindFishPlayback (NON_MATCHING) also sets MM3D's
 * unk_BD8, a second mask of the forms played (zora 1, human 2, goron 4, deku 8), tests
 * windFishFormsPlayed & sSpotlightIndexToForm[i] (mm: the other way round), inlines
 * EnToto_SetupTalk_StartAdditionalCutscene, and passes Actor_Spawn MM3D's last argument (1).
 * EnToto_Idle picks its text from six addresses of its own (0x58A968 to 0x58A994) where mm indexes sDialogSpeakData;
 * they hold the entries mm picks. */
#include "game/actors/En_Toto/z_en_toto.h"

extern "C" {

s32 EnToto_HandleTalk_AfterChoice(EnToto* self, PlayState* play) {
    if (self->speakData->arg == 2) {
        Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_WAIT);
    }
    return 0;
}

s32 EnToto_HandleTalk_SoundCheck_UpdatePlayedFlags(EnToto* self, PlayState* play) {
    if (play->msgCtx.ocarinaMode == OCARINA_MODE_END) {
        if (GET_PLAYER_FORM == PLAYER_FORM_HUMAN) {
            SET_WEEKEVENTREG(WEEKEVENTREG_PLAYED_WIND_FISH_AS_HUMAN);
        }
        if (GET_PLAYER_FORM == PLAYER_FORM_DEKU) {
            SET_WEEKEVENTREG(WEEKEVENTREG_PLAYED_WIND_FISH_AS_DEKU);
        }
        if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
            SET_WEEKEVENTREG(WEEKEVENTREG_PLAYED_WIND_FISH_AS_ZORA);
        }
        if (GET_PLAYER_FORM == PLAYER_FORM_GORON) {
            SET_WEEKEVENTREG(WEEKEVENTREG_PLAYED_WIND_FISH_AS_GORON);
        }
        return 1;
    }
    return 0;
}

s32 EnToto_SetupTalk_StopCutsceneAndResetTimer(EnToto* self, PlayState* play) {
    CutsceneManager_Stop(self->csId);
    self->timer = 0;
    return false;
}

static s32 EnToto_HandleTalk_Closing(EnToto* self, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) {
        return 1;
    }
    return 0;
}

static s32 EnToto_RunTalkStateSetupFunc(EnToto* self, PlayState* play) {
    return sTalkStateSetupFuncs[self->speakData->talkActionIndex](self, play);
}

void EnToto_SetupSoundCheck(EnToto* self, PlayState* play) {
    self->csId = self->actor.csId;
    self->speakData = ENTOTO_HELPED_GORMAN ? &sSoundCheckSpeakData[ENTOTO_SPEAKDATA_WIND_FISH_PROMPT]
                                           : &sSoundCheckSpeakData[ENTOTO_SPEAKDATA_SOUND_CHECK_REPLAY];
    EnToto_RunTalkStateSetupFunc(self, play);
    play->actorCtx.flags |= ACTORCTX_FLAG_5;
    self->faceChange.face = 0;
}

s32 EnToto_HandleTalk_Event(EnToto* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        return 1;
    }
    return 0;
}

s32 EnToto_HandleTalk_Choice(EnToto* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_CHOICE) && Message_ShouldAdvance(play)) {
        if (Message_GetChoiceIndex() != 0) {
            Audio_PlaySfx_MessageCancel();
        } else {
            Audio_PlaySfx_MessageDecide();
        }
        return ((Message_GetChoiceIndex() != 0) ? 0 : self->speakData->arg) + 1;
    }
    return 0;
}

s32 EnToto_SetupTalk_NextMessage(EnToto* self, PlayState* play) {
    if (self->speakData->textId != 0) {
        Message_ContinueTextbox(play, self->speakData->textId);
    } else {
        Message_CloseTextbox(play);
        EnToto_HandleTalk_AfterChoice(self, play);
    }
    if (self->speakData->talkActionIndex == ENTOTO_TALK_NEXT_MESSAGE) {
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_TOTO, -1);
    }
    return false;
}

s32 EnToto_HandleTalk_StartCutscene(EnToto* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->csId, &GET_PLAYER(play)->actor);
        return 1;
    }

    CutsceneManager_Queue(self->csId, 1);
    return 0;
}

s32 EnToto_HandleTalk_SoundCheck_WaitForPromptTextbox(EnToto* self, PlayState* play) {
    if (EnToto_HandleTalk_Closing(self, play)) {
        Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_END);
        return 1;
    }
    return 0;
}

s32 EnToto_HandleTalk_SoundCheck_WaitAdvanceText(EnToto* self, PlayState* play) {
    EnTotoSpotlight* targetSpotlight;

    if (DECR(self->timer) == 0) {
        if (!ENTOTO_HELPED_GORMAN) {
            targetSpotlight = &sSpotlightList[gCommonData.save.playerForm - 1];
            Message_StartTextbox(play,
                                 (self->speakData->talkActionIndex == ENTOTO_TALK_MOVE_PLAYER_TO_STAGE)
                                     ? targetSpotlight->promptTextId
                                     : targetSpotlight->rightLightTextId,
                                 NULL);
        }
        return 1;
    }
    return 0;
}

static void EnToto_TurnTowardsPlayer(EnToto* self) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 4, 0xFA0, 0x320);
}

s32 EnToto_HandleTalk_SoundCheck_MovePlayerToStage(EnToto* self, PlayState* play) {
    EnToto_TurnTowardsPlayer(self);
    if (Player_UpdateOverrideInput(play, &self->overrideInputEntry, 60.0f)) {
        Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_19);
        return EnToto_HandleTalk_SoundCheck_WaitAdvanceText(self, play);
    }
    return 0;
}

s32 EnToto_SetupTalk_StartAdditionalCutscene(EnToto* self, PlayState* play) {
    s16 prevCsId = self->csId;

    self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
    CutsceneManager_Queue(self->csId, 1);
    CutsceneManager_Stop(prevCsId);
    return false;
}

#ifdef NON_MATCHING
// The game reaches sSpotlightList from sSpotlightIndexToForm's literal (+0xDC), its neighbour in the file's data, which
// needs the data from C (4 words off); the rest is as built.
s32 EnToto_SetupTalk_InitWindFishPlayback(EnToto* self, PlayState* play) {
    Vec3f spawnPos;
    s32 i;

    self->windFishFormsPlayed = 0;
    self->unk_BD8 = 0;
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_PLAYED_WIND_FISH_AS_HUMAN)) {
        self->windFishFormsPlayed += WIND_FISH_PLAYED_HUMAN;
        self->unk_BD8 |= 2;
    }
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_PLAYED_WIND_FISH_AS_DEKU)) {
        self->windFishFormsPlayed += WIND_FISH_PLAYED_DEKU;
        self->unk_BD8 |= 8;
    }
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_PLAYED_WIND_FISH_AS_ZORA)) {
        self->windFishFormsPlayed += WIND_FISH_PLAYED_ZORA;
        self->unk_BD8 |= 1;
    }
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_PLAYED_WIND_FISH_AS_GORON)) {
        self->windFishFormsPlayed += WIND_FISH_PLAYED_GORON;
        self->unk_BD8 |= 4;
    }
    for (i = 0; i < ARRAY_COUNT(sSpotlightList); i++) {
        if ((GET_PLAYER_FORM != (i + 1)) && (self->windFishFormsPlayed & sSpotlightIndexToForm[i])) {
            Math_Vec3s_ToVec3f(&spawnPos, &sSpotlightList[i].pos);

            Actor_Spawn(&play->actorCtx, play, ACTOR_PLAYER, spawnPos.x, spawnPos.y, spawnPos.z, i + 2, 0, 0,
                        PLAYER_PARAMS(0xFF, PLAYER_START_MODE_F) | 0xFFFFF000, 1);
        }
    }
    EnToto_SetupTalk_StartAdditionalCutscene(self, play);
    if (ENTOTO_HELPED_GORMAN) {
        EnToto_SetupTalk_StartAdditionalCutscene(self, play);
    }
    return false;
}
#endif

s32 EnToto_SetupTalk_InitWindFishOcarinaStaff(EnToto* self, PlayState* play) {
    Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_68);
    Message_DisplayOcarinaStaff(play, sOcarinaActionWindFishPrompts[CUR_FORM]);
    return false;
}
s32 EnToto_HandleTalk_SetupMayorsResidence(EnToto* self, PlayState* play) {
    Player* player;

    if (EnToto_HandleTalk_Event(self, play)) {
        player = GET_PLAYER(play);
        FUN_00515538(&self->skelAnime, ENTOTO_ANIM_TALK_SITTING, -4.0f);
        if (player->transformation == PLAYER_FORM_ZORA) {
            if (!Flags_GetSwitch(play, ENTOTO_GET_ZORA_SPOKEN_FLAG(&self->actor))) {
                Flags_SetSwitch(play, ENTOTO_GET_ZORA_SPOKEN_FLAG(&self->actor));
                return 1;
            } else {
                return 3;
            }
        } else {
            if (!Flags_GetSwitch(play, ENTOTO_GET_OTHER_SPOKEN_FLAG(&self->actor))) {
                Flags_SetSwitch(play, ENTOTO_GET_OTHER_SPOKEN_FLAG(&self->actor));
                return 4;
            } else {
                return 7;
            }
        }
    }
    return 0;
}

static s32 EnToto_CheckIfPlayerInSpotlight(EnTotoSpotlight* spotlight, Player* player) {
    Vec3f pos;

    Math_Vec3s_ToVec3f(&pos, &spotlight->pos);
    if (Math_Vec3f_DistXZ(&player->actor.world.pos, &pos) < 10.0f) {
        return true;
    }
    return false;
}

s32 EnToto_HandleTalk_SoundCheck_WaitForPlayerToEnterSpotlight(EnToto* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    EnTotoSpotlight* targetSpotlight;
    s32 i;

    EnToto_TurnTowardsPlayer(self);

    // Player leaves the stage area
    if (player->actor.world.pos.z > -270.0f) {
        if (self->spotlights != NULL) {
            Actor_Kill(self->spotlights);
        }
        self->shouldCancelSoundCheck = true;
        return self->speakData->arg;
    }
    if (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        targetSpotlight = &sSpotlightList[GET_PLAYER_FORM - 1];

        // Player is in correct spotlight
        if (EnToto_CheckIfPlayerInSpotlight(targetSpotlight, player) &&
            (FUN_001df924(MessageMgr_Get()->window) || (MessageMgr_Get()->window->textId != 0x1889))) {
            Math_Vec3s_ToVec3f(&player->actor.world.pos, &targetSpotlight->pos);
            player->actor.shape.rot.y = 0;
            player->yaw = 0;
            return EnToto_HandleTalk_StartCutscene(self, play);
        }
        if (!ENTOTO_HELPED_GORMAN) {
            if (FUN_001df924(MessageMgr_Get()->window) || (MessageMgr_Get()->window->textId != 0x1889)) {
                for (i = 0; i < ARRAY_COUNT(sSpotlightList); i++) {
                    // Player is in incorrect spotlight
                    if (EnToto_CheckIfPlayerInSpotlight(&sSpotlightList[i], player)) {
                        if (self->timer < 15) {
                            self->timer++;
                            if (self->timer >= 15) {
                                Message_StartTextbox(play, sSpotlightList[GET_PLAYER_FORM - 1].wrongLightTextId, NULL);
                            }
                        }
                        return 0;
                    }
                }
            }
            self->timer = 0;
        }
    }
    return 0;
}

static void EnToto_SetMainAction(EnToto* self, PlayState* play, s32 index) {
    self->shouldPlaySoundCheckCompleteCutscene = false;
    self->actionFuncIndex = index;
    sActionSetupFuncs[self->actionFuncIndex](self, play);
}

static void EnToto_UpdateAnimation(EnToto* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime) && (self->actionFuncIndex == 1)) {
        if (FUN_00610858(&self->skelAnime) != ENTOTO_ANIM_WAVE_HELLO) {
            if ((Message_GetCurrentTextId() != 0x2A98) && (Message_GetCurrentTextId() != 0x2A99)) {
                if ((self->animIndex & 1) || (Rand_ZeroOne() > 0.5f)) {
                    self->animIndex = (self->animIndex + 1) & 3;
                }
            }
            FUN_0050f550(&self->skelAnime, sTalkSittingAnimations[self->animIndex]);
        } else {
            FUN_00512ba4(&self->skelAnime, 7);
        }
    }
    FaceChange_UpdateBlinkingNonHuman(&self->faceChange, 20, 80, 3);
}

static s32 EnToto_RunTalkStateHandlerFunc(EnToto* self, PlayState* play) {
    s32 nextOffset = sTalkStateHandlerFuncs[self->speakData->talkActionIndex](self, play);

    if (nextOffset != 0) {
        self->speakData += nextOffset;
        return EnToto_RunTalkStateSetupFunc(self, play);
    }
    return false;
}

void EnToto_Talk(EnToto* self, PlayState* play) {
    EnToto_UpdateAnimation(self, play);
    EnToto_TurnTowardsPlayer(self);
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        EnToto_SetMainAction(self, play, self->speakData->arg);
    } else {
        EnToto_RunTalkStateHandlerFunc(self, play);
    }
}

void EnToto_SoundCheck(EnToto* self, PlayState* play) {
    Player* player;

    EnToto_UpdateAnimation(self, play);
    if (!self->shouldPlaySoundCheckCompleteCutscene) {
        if (!EnToto_RunTalkStateHandlerFunc(self, play)) {
            return;
        }
        if ((self->speakData->arg != 0) && ENTOTO_HELPED_GORMAN) {
            self->shouldPlaySoundCheckCompleteCutscene = true;
            return;
        }
    } else {
        player = GET_PLAYER(play);
        if ((player->stateFlags1 & PLAYER_STATE1_400) && (player->av1.actionVar1 != 0)) {
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_CIRCUS_LEADERS_MASK, -1);
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_52, -1);
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_TOTO, -1);
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_GORMAN, -1);
        } else {
            return;
        }
    }

    EnToto_SetMainAction(self, play, 0);
    CutsceneManager_Stop(self->csId);
    play->actorCtx.flags &= ~ACTORCTX_FLAG_5;
}

static s32 EnToto_IsFacingPlayer(EnToto* self, s16 angle) {
    s16 diff;

    diff = self->actor.yawTowardsPlayer - self->actor.home.rot.y;
    if (ABS_ALT(diff) < angle) {
        return true;
    }
    return false;
}

void EnToto_Idle(EnToto* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    EnToto_UpdateAnimation(self, play);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        EnToto_SetMainAction(self, play, 1);

        if (play->sceneNum != SCENE_SONCHONOIE) {
            Flags_SetSwitch(play, ENTOTO_GET_ZORA_SPOKEN_FLAG(&self->actor));
        } else if (player->transformation == PLAYER_FORM_DEKU) {
            Flags_SetSwitch(play, ENTOTO_GET_DEKU_SPOKEN_FLAG(&self->actor));
        }
        self->shouldCancelSoundCheck = false;
        return;
    }

    if (((play->sceneNum == SCENE_MILK_BAR) &&
         !((CURRENT_TIME >= CLOCK_TIME(6, 0)) && (CURRENT_TIME <= (CLOCK_TIME(22, 13) + 7)))) ||
        ((play->sceneNum != SCENE_MILK_BAR) && EnToto_IsFacingPlayer(self, 0x2000))) {

        if (self->shouldCancelSoundCheck) {
            self->speakData = D_0068631C;
            self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            Actor_OfferTalkExchange(&self->actor, play, 9999.9f, 9999.9f, PLAYER_IA_NONE);
        } else {
            self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            Actor_OfferTalk(&self->actor, play, 50.0f);
            if (play->sceneNum == SCENE_SONCHONOIE) {
                if (player->transformation == PLAYER_FORM_DEKU) {
                    if (!Flags_GetSwitch(play, ENTOTO_GET_DEKU_SPOKEN_FLAG(&self->actor))) {
                        self->speakData = D_006863A4;
                    } else {
                        self->speakData = D_00686320;
                    }
                } else {
                    self->speakData = D_00686384;
                }
            } else if (ENTOTO_HELPED_GORMAN) {
                self->speakData = D_0068632C;
            } else if (!Flags_GetSwitch(play, ENTOTO_GET_ZORA_SPOKEN_FLAG(&self->actor))) {
                self->speakData = &D_00686374[0];
            } else {
                self->speakData = &D_00686374[1];
            }
        }

        self->actor.textId = self->speakData->textId;
    }
}
}
