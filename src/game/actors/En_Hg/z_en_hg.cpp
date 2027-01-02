/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hg/z_en_hg.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the player, which is read as
 * the Actor it is rather than through GET_PLAYER's cast to Player. EnHg_HandleCutscene changes animation through MM3D's
 * Actor_ChangeAnimationByInfo with the actor first (FUN_0043f6ec), checks the end frame with FUN_0022dc60(skel,
 * endFrame, 2/3), and compares the cue id the other way round; EnHg_SetupWait is static (MM3D inlines it).
 * FUN_002df7c0 is mm's EnHg_Destroy, the destroy slot of the profile at 0x6789B0; MM3D also frees the skeleton
 * (FUN_001fd148, 0x2DF7D8).
 * FUN_0035ca3c is mm's EnHg_Update, the update slot of the same profile, with EnHg_UpdateCollision,
 * EnHg_WaitForPlayerAction, EnHg_HandleTatlDialog and EnHg_PlayRedeadSfx inlined. MM3D's differences: after the action,
 * a pending Tatl hint is set once the ocarina is put away (0x35CA50 to 0x35CAAC); the skeleton is updated by
 * FUN_004cfab0; and the Song of Healing out of human form only marks that hint as pending (0x35CC2C). */
#include "game/actors/En_Hg/z_en_hg.h"

extern "C" {

void FUN_002df7c0(Actor* thisx, PlayState* play) {
    EnHg* self = (EnHg*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

void EnHg_ChasePlayerWait(EnHg* self, PlayState* play) {
    Actor* player = play->actorCtx.actorLists[ACTORCAT_PLAYER].head;

    if (Math_Vec3f_DistXZ(&player->world.pos, &self->actor.home.pos) < 200.0f) {
        EnHg_SetupChasePlayer(self);
    }
}

void EnHg_HandleCutscene(EnHg* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_484)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_484);

        if (play->csCtx.actorCues[cueChannel]->id != self->csIdList[3]) {
            self->csIdList[3] = play->csCtx.actorCues[cueChannel]->id;
            switch (play->csCtx.actorCues[cueChannel]->id) {
                case 1:
                    self->animIndex = HG_ANIM_IDLE;
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_IDLE);
                    break;

                case 2:
                    self->csIdList[2] = 0;
                    self->animIndex = HG_ANIM_LEAN_FORWARD;
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_LEAN_FORWARD);
                    break;

                case 3:
                    self->csIdList[2] = 0;
                    self->animIndex = HG_ANIM_CURL_UP;
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_CURL_UP);
                    break;

                case 4:
                    self->csIdList[2] = 0;
                    self->animIndex = HG_ANIM_PANIC;
                    if ((self->csIdIndex == HG_CS_GET_MASK) || (self->csIdIndex == HG_CS_SONG_OF_HEALING)) {
                        Audio_PlaySfx_2(NA_SE_EN_HALF_REDEAD_TRANS);
                    }
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_PANIC);
                    break;

                case 5:
                    self->animIndex = HG_ANIM_LURCH_FORWARD;
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_LURCH_FORWARD);
                    break;

                case 6:
                    SET_WEEKEVENTREG(WEEKEVENTREG_75_20);
                    Actor_Kill(&self->actor);
                    break;

                default:
                    break;
            }
        } else if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
            switch (self->animIndex) {
                case HG_ANIM_LEAN_FORWARD:
                    self->animIndex = HG_ANIM_REACH_FORWARD;
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_REACH_FORWARD);
                    break;

                case HG_ANIM_CURL_UP:
                    self->animIndex = HG_ANIM_CROUCHED_PANIC;
                    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_CROUCHED_PANIC);
                    break;

                default:
                    break;
            }
        }

        switch (self->animIndex) {
            case HG_ANIM_LEAN_FORWARD:
            case HG_ANIM_REACH_FORWARD:
                Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_HALF_REDEAD_LOOP_FLAGGED);
                break;

            case HG_ANIM_CURL_UP:
            case HG_ANIM_CROUCHED_PANIC:
                Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_HALF_REDEAD_SCREAME_FLAGGED);
                break;

            case HG_ANIM_PANIC:
                if ((self->csIdIndex == HG_CS_FIRST_ENCOUNTER) || (self->csIdIndex == HG_CS_SUBSEQUENT_ENCOUNTER)) {
                    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_HALF_REDEAD_SCREAME_FLAGGED);
                }
                break;

            default:
                break;
        }

        Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
        return;

    } else if (play->csCtx.state == CS_STATE_IDLE) {
        EnHg_SetupWait(self);
    }

    self->csIdList[3] = 99;
}

static u32 sHasSoundPlayed = false;

static inline void EnHg_SetupReactToHit(EnHg* self) {
    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_RECOIL);
    self->actionFunc = FUN_0029839c;
}

static inline void EnHg_SetupCutscene(EnHg* self) {
    self->actionFunc = EnHg_PlayCutscene;
}

static inline void EnHg_HandleTatlDialog(EnHg* self, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_NONE) {
        if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
            Message_StartTextbox(play, 0x24F, &self->actor);
        } else {
            Actor_OfferTalk(&self->actor, play, 80.0f);
        }
    }
}

static inline void EnHg_PlayRedeadSfx(EnHg* self, PlayState* play) {
    if (self->actor.colChkInfo.health == 1) {
        if ((self->actionFunc == EnHg_ChasePlayer) || (self->actionFunc == FUN_0029839c) ||
            (self->actionFunc == EnHg_ChasePlayerWait)) {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_HALF_REDEAD_LOOP_FLAGGED);
        }
    }
}

static inline void EnHg_UpdateCollision(EnHg* self, PlayState* play) {
    if (self->actor.colChkInfo.health != 0) {
        if (self->collider.base.acFlags & AC_HIT) {
            self->collider.base.acFlags &= ~AC_HIT;
            EnHg_SetupReactToHit(self);
        }
        Collider_UpdateCylinder(&self->actor, &self->collider);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
        if ((self->actionFunc != FUN_0029839c) && (self->actionFunc != EnHg_PlayCutscene) &&
            (self->actionFunc != EnHg_HandleCutscene)) {
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
        }
    }
}

static inline void EnHg_WaitForPlayerAction(EnHg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    // If the player has gone upstairs this interaction will not trigger
    if ((self->actor.colChkInfo.health != 1) || (fabsf(self->actor.playerHeightRel) >= 80.0f)) {
        return;
    }

    if (player->stateFlags2 & PLAYER_STATE2_USING_OCARINA) {
        if (!sHasSoundPlayed) {
            Audio_PlaySfx(NA_SE_SY_TRE_BOX_APPEAR);
        }
        sHasSoundPlayed = true;
    } else {
        sHasSoundPlayed = false;
    }

    if (play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) {
        if (play->msgCtx.lastPlayedSong == OCARINA_SONG_HEALING) {
            if (GET_PLAYER_FORM == PLAYER_FORM_HUMAN) {
                if (func_001F3D5C(ITEM_MASK_GIBDO) == ITEM_MASK_GIBDO) {
                    self->csIdIndex = HG_CS_SONG_OF_HEALING;
                } else {
                    self->csIdIndex = HG_CS_GET_MASK;
                }

                EnHg_SetupCutscene(self);
            } else {
                self->unk_A80 = true;
            }
        }
    } else {
        if ((self->actor.xzDistToPlayer < 60.0f) && (fabsf(self->actor.playerHeightRel) < 40.0f)) {
            if ((self->actionFunc != EnHg_PlayCutscene) && (self->actionFunc != EnHg_HandleCutscene)) {
                if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_61_02)) {
                    SET_WEEKEVENTREG(WEEKEVENTREG_61_02);
                    self->csIdIndex = HG_CS_FIRST_ENCOUNTER;
                } else {
                    self->csIdIndex = HG_CS_SUBSEQUENT_ENCOUNTER;
                }

                EnHg_SetupCutscene(self);
                return;
            }
        }

        EnHg_HandleTatlDialog(self, play);
    }
}

void FUN_0035ca3c(Actor* thisx, PlayState* play) {
    EnHg* self = (EnHg*)thisx;

    self->actionFunc(self, play);

    if (self->unk_A80 && (play->msgCtx.ocarinaMode == OCARINA_MODE_END) &&
        (CutsceneManager_GetCurrentCsId() == CS_ID_NONE)) {
        Player* player = GET_PLAYER(play);

        if (player->unk_11DCE == 0) {
            player->unk_11DCE = CS_ID_GLOBAL_TALK;
        }
        player->tatlTextId = -0x1BB1;
        self->unk_A80 = false;
    }

    FUN_004cfab0(&self->skelAnime);
    EnHg_UpdateCollision(self, play);
    EnHg_WaitForPlayerAction(self, play);
    Actor_UpdateBgCheckInfo(play, &self->actor, 30.0f, 25.0f, 0.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);
    EnHg_PlayRedeadSfx(self, play);
}
}
