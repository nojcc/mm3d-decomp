/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_001ef0a0 is mm's Player_Action_33, with func_8082DC64, func_8083B32C, func_80839E74 and the floor sounds inlined,
 * and FUN_00230e44 its func_808482E0. `this` is `self`. MM3D's, in FUN_001ef0a0: the animations are numbers (0x1EF0E0,
 * 0x1EF20C); the ledge's limit is compared the other way round (0x1EF15C); the second test
 * of the interrupt is > PLAYER_INTERRUPT_NEW_ACTION (0x1EF1B0; mm's >= PLAYER_INTERRUPT_MOVE), whose frames are 3
 * (0x1EF0F8; mm's 4); unk_ABC is cleared before the flags (0x1EF1F8); func_8083B32C is called when animation 30's last
 * frame isn't 0 (0x1EF298; mm tests for frame 30); FUN_0021fad8 stands for Player_AnimSfx_PlayFloorLand (0x1EF248);
 * animation 352 lands at frame 52, or 63 without the voice (0x1EF324 to 0x1EF338); the frame past 5 is tested by
 * FUN_0022dd30 (0x1EF278); and the jump off the floor tests the boots and has a second sound (0x1EF340 to 0x1EF390). In
 * FUN_00230e44: texts 0x1C and 0x1D queue events for the notebook first (0x230EA4 to 0x230EFC), Audio_PlayFanfare takes
 * 1 (0x230F9C), unk_C535 is cleared, and nextCutsceneIndex is set after the transition (0x230FCC to 0x230FEC). The
 * small fanfare's range starts at item 5 (0x230F58), as mm's does with GI_RUPEE_PURPLE, whose id here is 0xBA.
 * FUN_0021ea8c is mm's Player_Action_19: Player_UpperAction_5 ends it too, beside mm's Player_UpperAction_3
 * (FUN_00200c00), the interrupt tests are > PLAYER_INTERRUPT_NEW_ACTION (0x21EB04, 0x21EBE8; mm's
 * >= PLAYER_INTERRUPT_MOVE, the same test), and unk_89 is cleared after the change of animation (0x21EB9C).
 * FUN_00221488 is mm's func_80839CD8: the phase wraps by unk_12AA1 (0x2214BC; mm's 29), FUN_0022db94 picks the Giant's
 * Mask's animation 0x26 or rows 45 and 46 of D_0068E024 (0x2214F4, 0x2215B8), -1 plays nothing (0x22153C), and unk_89
 * is cleared (0x22158C). */
#include "z3Dplayer.h"
#include "global.h"

extern "C" {

// mm's func_8082DC64.
// mm's func_8083B32C.
static inline void func_8083B32C(PlayState* play, Player* self, f32 arg2) {
    self->stateFlags1 |= PLAYER_STATE1_40000;
    self->stateFlags1 &= ~PLAYER_STATE1_8000000;
    func_8082DC64(play, self);

    if (FUN_001ea950(play, self, arg2, 500)) {
        Player_PlaySfx(self, 0x1000039);
    }
    func_80123140(play, self);
}

// mm's func_80839E74 with the morph as a parameter: 0x1E938C to 0x1E93A0 picks one of two before the same calls.
static inline void func_80839E74(Player* self, PlayState* play, f32 morphFrames) {
    FUN_001d2ec8(play, self, (void*)FUN_001fc924, 1);
    FUN_00226e64(play, self, Player_GetIdleAnim(self), morphFrames);
    self->yaw = self->actor.shape.rot.y;
}

// mm's Player_GetFloorSfxByAge; MM3D's sound ids are words.
// mm's Player_AnimSfx_PlayFloorJump.
void FUN_001ef0a0(Player* self, PlayState* play) {
    s32 animFinished;
    f32 frame;
    s32 interruptResult;

    self->stateFlags2 |= PLAYER_STATE2_20;
    animFinished = PlayerAnimation_Update(play, &self->skelAnime);

    if (self->skelAnime.unk_3C.animation == 210) {
        self->speedXZ = 1.0f;
        if (FUN_0022dc64(&self->skelAnime, 8.0f, 1.0f)) {
            f32 speed = self->yDistToLedge;

            speed = (self->ageProperties->unk_0C < speed) ? self->ageProperties->unk_0C : speed;
            if (self->stateFlags1 & PLAYER_STATE1_8000000) {
                speed *= 0.085f;
            } else {
                speed *= 0.072f;
            }

            if (self->transformation == PLAYER_FORM_HUMAN) {
                speed += 1.0f;
            }

            FUN_001ee910(play, self, -1, speed, 0x100080D);
            self->av2.actionVar2 = -1;
        }
    } else {
        interruptResult = Player_TryActionInterrupt(play, self, &self->skelAnime, 3.0f);

        if (interruptResult == PLAYER_INTERRUPT_NEW_ACTION) {
            self->stateFlags1 &= ~(PLAYER_STATE1_4 | PLAYER_STATE1_4000 | PLAYER_STATE1_40000);
            return;
        }

        if (animFinished || (interruptResult > PLAYER_INTERRUPT_NEW_ACTION)) {
            func_80839E74(self, play, -2.0f);
            self->unk_ABC = 0.0f;
            self->stateFlags1 &= ~(PLAYER_STATE1_4 | PLAYER_STATE1_4000 | PLAYER_STATE1_40000);
            return;
        }

        frame = 0.0f;
        s32 playVoice = true;

        if (self->skelAnime.unk_3C.animation == 352) {
            if (FUN_00224424(&self->skelAnime, 30)) {
                func_8083B32C(play, self, 10.0f);
            }
            if (self->skelAnime.unk_3C.curFrame < 60.0f) {
                frame = 52.0f;
            } else {
                frame = 63.0f;
                playVoice = false;
            }
        } else if (self->skelAnime.unk_3C.animation == 209) {
            frame = 30.0f;
        } else if (self->skelAnime.unk_3C.animation == 208) {
            frame = 16.0f;
        }

        if (FUN_0022dc64(&self->skelAnime, frame, 1.0f)) {
            FUN_0021fad8(self, play);
            if (playVoice) {
                Player_AnimSfx_PlayVoice(self, 0x10007FD);
            }
        }

        if ((self->skelAnime.unk_3C.animation == 208) || (FUN_0022dd30(&self->skelAnime, 5.0f) > 0.0f)) {
            if (self->av2.actionVar2 == 0) {
                Player_AnimSfx_PlayFloorJump(self);
                self->av2.actionVar2 = 1;
            }
            Math_SmoothStepToF(&self->unk_ABC, 0.0f, 0.1f, 400.0f, 150.0f);
        }
    }
}

s32 FUN_00230e44(PlayState* play, Player* self) {
    if (self->getItemId == GI_NONE) {
        return true;
    }

    if (self->av1.actionVar1 == 0) {
        GetItemEntry* giEntry = &D_0068F220[self->getItemId - 1];

        self->av1.actionVar1 = 1;

        switch (giEntry->textId) {
            case 0x1C:
                Message_BombersNotebookQueueEvent(play, 0xFD, giEntry->textId);
                Message_BombersNotebookQueueEvent(play, 0xFE, giEntry->textId);
                break;

            case 0x1D:
                Message_BombersNotebookQueueEvent(play, 0x103, giEntry->textId);
                Message_BombersNotebookQueueEvent(play, 0x104, giEntry->textId);
                break;
        }

        Message_StartTextbox(play, giEntry->textId, &self->actor);
        Item_Give(play, giEntry->itemId);

        if ((self->getItemId >= GI_MASK_DEKU) && (self->getItemId <= GI_MASK_KAFEIS_MASK)) {
            Audio_PlayFanfare(0x1000037, 1);
        } else if (((self->getItemId >= GI_RUPEE_GREEN) && (self->getItemId <= GI_RUPEE_10)) ||
                   (self->getItemId == GI_RECOVERY_HEART)) {
            Audio_PlaySfx(0x100079D);
        } else {
            s32 seqId;

            if ((self->getItemId == GI_HEART_CONTAINER) ||
                ((self->getItemId == GI_HEART_PIECE) && EQ_MAX_QUEST_HEART_PIECE_COUNT)) {
                seqId = 0x1000024;
            } else if ((self->getItemId == GI_HEART_PIECE) ||
                       ((self->getItemId >= 5) && (self->getItemId <= GI_RUPEE_HUGE))) {
                seqId = 0x1000039;
            } else {
                seqId = 0x1000022;
            }

            Audio_PlayFanfare(seqId, 1);
        }
    } else if (Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) {
        if (self->getItemId == GI_OCARINA_OF_TIME) {
            play->nextEntrance = ENTRANCE(CUTSCENE, 0);
            play->transitionTrigger = TRANS_TRIGGER_START;
            play->transitionType = TRANS_TYPE_FADE_WHITE;
            play->unk_C535 = 0;
            gCommonData.nextCutsceneIndex = 0xFFF2;
            gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
            self->stateFlags1 &= ~PLAYER_STATE1_20000000;
            FUN_0022b518(play, NULL, PLAYER_CSACTION_WAIT);
        }
        self->getItemId = GI_NONE;
    }

    return false;
}

// mm's Player_Action_19.
void FUN_0021ea8c(Player* self, PlayState* play) {
    Player_DecelerateToZero(self);

    if (self->av1.actionVar1 == 0) {
        D_0068D59C.upperBodyIsBusy = FUN_001df294(self, play);
        if ((self->upperActionFunc == FUN_00200c00) || (self->upperActionFunc == Player_UpperAction_5) ||
            (Player_TryActionInterrupt(play, self, &self->skelAnimeUpper, 4.0f) > PLAYER_INTERRUPT_NEW_ACTION)) {
            FUN_001d2ec8(play, self, (void*)FUN_001dd828, 1);
        }
    } else {
        s32 interruptResult;

        self->stateFlags1 |= PLAYER_STATE1_400000;

        interruptResult = Player_TryActionInterrupt(play, self, &self->skelAnime, 4.0f);

        if ((interruptResult != PLAYER_INTERRUPT_NEW_ACTION) &&
            ((interruptResult > PLAYER_INTERRUPT_NEW_ACTION) || PlayerAnimation_Update(play, &self->skelAnime))) {
            s32 anim;
            f32 endFrame;

            FUN_001d2ec8(play, self, (void*)FUN_0021ba40, 1);
            FUN_00230d7c(self);
            anim = D_0068E024[PLAYER_ANIMGROUP_defense][self->modelAnimType];
            endFrame = FUN_00224424(&self->skelAnime, anim);
            PlayerAnimation_Change(play, &self->skelAnime, anim, 1.0f, endFrame, endFrame, ANIMMODE_ONCE, 0.0f);
            SkelAnime_SetUnk89(&self->skelAnime, 0);
        }
    }
}

// mm's func_80839CD8.
void FUN_00221488(Player* self, PlayState* play) {
    s32 anim;
    f32 var_fv0 = self->unk_B38 - 3.0f;

    if (var_fv0 < 0.0f) {
        var_fv0 += self->unk_12AA1;
    }

    if (var_fv0 < 14.0f) {
        if (FUN_0022db94(self)) {
            if (self->currentMask == PLAYER_MASK_GIANT) {
                anim = 0x26;
            } else {
                anim = D_0068E024[45][self->modelAnimType];
            }
        } else {
            anim = D_0068E024[PLAYER_ANIMGROUP_walk_endL][self->modelAnimType];
        }
        var_fv0 = 11.0f - var_fv0;
        if (var_fv0 < 0.0f) {
            var_fv0 = -var_fv0 * 1.375f;
        }
        var_fv0 /= 11.0f;
    } else {
        if (FUN_0022db94(self)) {
            if (self->currentMask == PLAYER_MASK_GIANT) {
                anim = 0x26;
            } else {
                anim = D_0068E024[46][self->modelAnimType];
            }
        } else {
            anim = D_0068E024[PLAYER_ANIMGROUP_walk_endR][self->modelAnimType];
        }
        var_fv0 = 26.0f - var_fv0;
        if (var_fv0 < 0.0f) {
            var_fv0 = -var_fv0 * 2;
        }
        var_fv0 /= 12.0f;
    }

    if (anim != -1) {
        PlayerAnimation_Change(play, &self->skelAnime, anim, 1.0f, 0.0f, FUN_00224424(&self->skelAnime, anim),
                               ANIMMODE_ONCE, 4.0f * var_fv0);
        SkelAnime_SetUnk89(&self->skelAnime, 0);
    }
    self->yaw = self->actor.shape.rot.y;
}
}
