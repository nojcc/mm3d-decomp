/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - mm's PictoActor is the actor (self->actor for mm's this->picto.actor);
 * - EnMnk_Monkey_SetAnim, EnMnk_MonkeyHanging_SetAnim, EnMnk_SpawnWaterEffects and EnMnk_StartNextPath are external as
 *   in mm, though the game has them only inlined (symbols/removed.csv).
 * - EnMnk_StartNextPath stores the speed before it reads the path index, mm after. The game does so at 0x4C4EC0 and
 *   0x417DC0. Where it reads the index first (0x417E1C, 0x3EBE2C), the compiler does too from this order; from mm's
 * order it reads the index first everywhere.
 * - EnMnk_SpawnWaterEffects passes the position to each spawn (0x4C4F6C, 0x4C4F8C), where mm keeps it in a local.
 * EnMnk_Monkey_WaitToRunAndWaitAtEachPoint (0x4C4E5C): the effects come on the frame the animation ends on (0x4C4F08 to
 * 0x4C4F3C), where mm tests frame 0, and on frame 14. func_80AB60FC has the same test (0x446B24), so it is a function
 * here, EnMnk_IsAnimAtEnd; the name is ours. FUN_004cfac0 is Animation_OnFrame with the play speed.
 * EnMnk_Monkey_UnapproachPlayer: the step is 2/3 of mm's (0x3C1248), the skeleton is updated by FUN_004cfab0
 * (0x3C1230), and the radius is cleared before the flag (0x3C1288). EnMnk_PlayWalkSfx and EnMnk_PlayWaterWalkSfx test
 * the frame with FUN_0022dc60 at 2/3 speed (0x3C12A4, 0x446BDC), where mm calls Animation_OnFrame. The other functions
 * below that call FUN_004cfab0 do so at 0x446AD4, 0x3EBE80, 0x3EC1CC and 0x385A88; EnMnk_Monkey_ApproachPlayer's step
 * is 2/3 of mm's (0x385AA0). EnMnk_MonkeyHanging_RaiseFromDunk2 and EnMnk_MonkeyHanging_RaiseFromDunk (0x37406C,
 * 0x384F70): mm's 0x320 and 0.01f are 0x215 and 0.01f * 2.0f / 3.0f, as in Dunk2 and Dunk, and mm's 240 is 360
 * (0x3740CC, 0x384FCC). EnMnk_MonkeyHanging_Dunk2 and EnMnk_MonkeyHanging_Dunk, with EnMnk_MonkeyHanging_MakeSplash
 * (static: MM3D inlines it) and mm's two splash colours, the file's data. In Dunk2 and Dunk (0x3E0DA0, 0x3EB8F8),
 * MM3D's differences:
 * - mm's 0x320 a frame is 0x215 (0x3E0DE4, 0x3EB93C);
 * - mm's 0.01f is 0.01f * 2.0f / 3.0f (0x3E0E6C, 0x3EB9D0);
 * - the splash comes with 15 frames left, mm's 10 (0x3E0DE0, 0x3EB938);
 * - the wait after is 30, mm's 20 (0x3E0E58, 0x3EB9BC);
 * - Dunk plays no sound while the cutscene is 16 (0x3EB95C).
 * MM3D's wait in EnMnk_MonkeyHanging_PauseDuringDunk2 and PauseDuringDunk, which Dunk2 and Dunk set, is 90, mm's
 * 60 (0x43E2E0, 0x44678C). FUN_004b0f90 is EnMnk_MonkeyHanging_ChangeAnim.
 * EnMnk_Monkey_WaitForPlayerApproach (0x417F5C) is mm's; FUN_00388b80 is EnMnk_Monkey_MoveRelativeToPlayer and
 * FUN_0046e92c EnMnk_Monkey_WaitToRun.
 * EnMnk_Monkey_TalkAfterSaved is mm's; it reads the text id through Message_GetCurrentTextId.
 * func_80AB9084 (0x5767E4): mm's Animation_OnFrame is FUN_0022dc60 at 2/3 speed (0x5769D0). The frame is read through
 * SkelAnimeUnk3C's GetCurFrame, the getter the three EnKaizoku functions named at its declaration (z3Dactor.h) need
 * too: the game loads the frame into a core register (0x5769A8). */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

Color_RGBA8 sMonkeyHangingSplashPrimColor = { 255, 255, 155, 255 };
Color_RGBA8 sMonkeyHangingSplashEnvColor = { 255, 100, 0, 255 };

void EnMnk_MonkeyHanging_SetAnim(EnMnk* self, s32 animIndex) {
    FUN_004b0f90(self, animIndex, ANIMMODE_LOOP, -5.0f);
}

void EnMnk_Monkey_SetAnim(EnMnk* self, s32 animIndex) {
    EnMnk_Monkey_ChangeAnim(self, animIndex, ANIMMODE_LOOP, -5.0f);
}

void EnMnk_SpawnWaterEffects(EnMnk* self, PlayState* play) {
    EffectSsGRipple_Spawn(play, &self->actor.world.pos, 150, 500, 0);
    EffectSsGSplash_Spawn(play, &self->actor.world.pos, NULL, NULL, 0, 200);
}

void EnMnk_StartNextPath(EnMnk* self, PlayState* play) {
    s32 pathIndex;

    EnMnk_Monkey_SetAnim(self, 1);
    self->actor.speed = 0.0f;
    pathIndex = self->pathIndex;
    if (pathIndex != PATH_INDEX_NONE) {
        self->path = &play->setupPathList[pathIndex];
    } else {
        self->path = NULL;
    }
}

// Whether the animation reached the frame it ends on, which is its start frame when it plays backwards.
static inline s32 EnMnk_IsAnimAtEnd(SkelAnime* skelAnime) {
    return (skelAnime->unk_3C.playSpeed < 0.0f) ? FUN_0022dc60(skelAnime, skelAnime->unk_3C.startFrame, 2.0f / 3.0f)
                                                : FUN_0022dc60(skelAnime, skelAnime->unk_3C.endFrame, 2.0f / 3.0f);
}

#ifdef NON_MATCHING
// 7 words off: play and NA_SE_EV_MONKEY_VO_WALK (loaded at 0x446B14) are in each other's registers (0x446AC4).
static void EnMnk_PlayWaterWalkSfx(EnMnk* self) {
    if (FUN_0022dc60(&self->skelAnime, 1.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_VO_WALK);
        Actor_PlaySfx(&self->actor, NA_SE_EV_WALK_WATER);
    }
}

void func_80AB60FC(EnMnk* self, PlayState* play) {
    f32 depthInWater;

    FUN_004cfab0(&self->skelAnime);
    if (FUN_002c09e8(self, 0) != 0) {
        self->pathIndex = self->path->additionalPathIndex;
        if (self->pathIndex == ADDITIONAL_PATH_INDEX_NONE) {
            Flags_SetSwitch(play, MONKEY_GET_SWITCH_FLAG(&self->actor) + 1);
            Actor_Kill(&self->actor);
            return;
        }
    }

    depthInWater = self->actor.depthInWater;
    if (depthInWater > 0.0f) {
        self->actor.world.pos.y += depthInWater;
        if (EnMnk_IsAnimAtEnd(&self->skelAnime)) {
            EnMnk_SpawnWaterEffects(self, play);
        }
        EnMnk_PlayWaterWalkSfx(self);
        return;
    }
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnMnk_PlayWalkSfx(self);
    }
}
#endif

#ifdef NON_MATCHING
// About 35 words off: the game keeps the actor in two registers (0x3EBD3C, 0x3EBE68).
void func_80AB61E8(EnMnk* self, PlayState* play) {
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.world.rot.y, 2, 0xBB8, 0xC8);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x7D9:
                Message_ContinueTextbox(play, 0x7DA);
                EnMnk_Monkey_SetAnim(self, 3);
                break;

            case 0x7DA:
                Message_ContinueTextbox(play, 0x7DB);
                EnMnk_Monkey_SetAnim(self, 2);
                break;

            case 0x7DB:
                Message_CloseTextbox(play);
                EnMnk_StartNextPath(self, play);
                self->destPointIndex = 0;
                self->actionFunc = func_80AB60FC;
                self->actor.velocity.y = -20.0f;
                self->actor.terminalVelocity = -20.0f;
                break;

            default:
                break;
        }
    }
    FUN_004cfab0(&self->skelAnime);
}
#endif

void EnMnk_Monkey_WaitToRunAndWaitAtEachPoint(EnMnk* self, PlayState* play) {
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    SkelAnime_Update(&self->skelAnime);

    if (self->actor.xzDistToPlayer < 160.0f) {
        self->flags |= MONKEY_FLAGS_80;
        EnMnk_StartNextPath(self, play);
        self->actionFunc = FUN_00491e70;
        self->flags &= ~MONKEY_FLAGS_1;
        self->flags &= ~MONKEY_FLAGS_2;
    }

    if (!(self->flags & MONKEY_FLAGS_40)) {
        if (EnMnk_IsAnimAtEnd(&self->skelAnime) || FUN_004cfac0(&self->skelAnime, 14.0f, 2.0f / 3.0f)) {
            EnMnk_SpawnWaterEffects(self, play);
        }
    }

    if (FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3.0f)) {
        if ((self->unk_3D4 % 4) != 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_VO_JOY);
        }
        self->unk_3D4++;
    }
}

void EnMnk_Monkey_UnapproachPlayer(EnMnk* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    self->approachPlayerRadius -= 5.0f * 2.0f / 3.0f;
    FUN_00388b80(self, play);
    if (self->approachPlayerRadius < 4.0f) {
        EnMnk_Monkey_SetAnim(self, 0);
        self->actionFunc = EnMnk_Monkey_WaitForPlayerApproach;
        self->approachPlayerRadius = 0.0f;
        self->flags &= ~MONKEY_FLAGS_10;
    }
    EnMnk_PlayWalkSfx(self);
    if ((MONKEY_GET_TYPE(&self->actor) == MONKEY_OUTSIDEWOODS) && (MONKEY_GET_SWITCH_FLAG(&self->actor) != 0x7F) &&
        Flags_GetSwitch(play, MONKEY_GET_SWITCH_FLAG(&self->actor))) {
        EnMnk_Monkey_SetAnim(self, 2);
        self->actionFunc = FUN_0046e92c;
    }
}

#ifdef NON_MATCHING
// About 39 words off: the game shifts the type before it compares it (0x3EC1F8).
void FUN_003ec1b8(EnMnk* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    FUN_00388b80(self, play);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (MONKEY_GET_TYPE(&self->actor) == MONKEY_OUTSIDECHAMBER) {
            EnMnk_Monkey_SetAnim(self, 2);
        } else {
            EnMnk_Monkey_SetAnim(self, 5);
        }
        self->unk_3E0 = 6;
        self->actionFunc = FUN_00417b9c;
        if (MONKEY_GET_SWITCH_FLAG(&self->actor) != 0x7F) {
            Flags_SetSwitch(play, MONKEY_GET_SWITCH_FLAG(&self->actor));
        }
    } else if ((MONKEY_GET_TYPE(&self->actor) == MONKEY_OUTSIDEWOODS) &&
               (MONKEY_GET_SWITCH_FLAG(&self->actor) != 0x7F) &&
               Flags_GetSwitch(play, MONKEY_GET_SWITCH_FLAG(&self->actor))) {
        EnMnk_Monkey_SetAnim(self, 2);
        self->actionFunc = FUN_0046e92c;
    } else if (self->actor.xzDistToPlayer > 150.0f) {
        EnMnk_Monkey_SetAnim(self, 1);
        self->flags |= MONKEY_FLAGS_10;
        self->actionFunc = EnMnk_Monkey_UnapproachPlayer;
    } else if (self->actor.xzDistToPlayer < 100.0f) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
#endif

#ifdef NON_MATCHING
// About 40 words off: the game shifts the type before it compares it (0x385AC0).
void EnMnk_Monkey_ApproachPlayer(EnMnk* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    self->approachPlayerRadius += 5.0f * 2.0f / 3.0f;
    FUN_00388b80(self, play);

    if (self->approachPlayerRadius > 84.0f) {
        if (MONKEY_GET_TYPE(&self->actor) == MONKEY_OUTSIDECHAMBER) {
            EnMnk_Monkey_SetAnim(self, 7);
        } else {
            EnMnk_Monkey_SetAnim(self, 2);
        }
        self->actionFunc = FUN_003ec1b8;
    }

    EnMnk_PlayWalkSfx(self);

    if ((MONKEY_GET_TYPE(&self->actor) == MONKEY_OUTSIDEWOODS) && (MONKEY_GET_SWITCH_FLAG(&self->actor) != 0x7F) &&
        Flags_GetSwitch(play, MONKEY_GET_SWITCH_FLAG(&self->actor))) {
        EnMnk_Monkey_SetAnim(self, 2);
        self->actionFunc = FUN_0046e92c;
    }
}
#endif

void EnMnk_Monkey_WaitForPlayerApproach(EnMnk* self, PlayState* play) {
    FUN_00388b80(self, play);
    SkelAnime_Update(&self->skelAnime);

    if (self->actor.xzDistToPlayer < 200.0f) {
        EnMnk_Monkey_SetAnim(self, 1);
        self->actionFunc = EnMnk_Monkey_ApproachPlayer;
    }

    if ((MONKEY_GET_TYPE(&self->actor) == MONKEY_OUTSIDEWOODS) && (MONKEY_GET_SWITCH_FLAG(&self->actor) != 0x7F) &&
        Flags_GetSwitch(play, MONKEY_GET_SWITCH_FLAG(&self->actor))) {
        EnMnk_Monkey_SetAnim(self, 2);
        self->actionFunc = FUN_0046e92c;
    }
}

#ifdef NON_MATCHING
// About 15 words off: the game's body is one word longer (0x4462E8).
void EnMnk_Monkey_FollowPathAndWait(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (FUN_002c09e8(self, 2) != 0) {
        self->pathIndex = self->path->additionalPathIndex;
        if (self->pathIndex == ADDITIONAL_PATH_INDEX_NONE) {
            Flags_SetSwitch(play, MONKEY_GET_SWITCH_FLAG(&self->actor));
            Actor_Kill(&self->actor);
            return;
        }
        EnMnk_Monkey_SetAnim(self, 0);
        self->actionFunc = EnMnk_Monkey_WaitToFollowPath;
        self->actor.speed = 0.0f;
    }
    EnMnk_PlayWalkSfx(self);
}
#endif

void EnMnk_Monkey_WaitToTalkAfterSaved(EnMnk* self, PlayState* play) {
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    SkelAnime_Update(&self->skelAnime);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = EnMnk_Monkey_TalkAfterSaved;
        EnMnk_Monkey_SetAnim(self, 7);
    } else if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play)) {
        Actor_OfferTalk(&self->actor, play, 110.0f);
    }
}

#ifdef NON_MATCHING
// 5 words off: the registers of the flags (0x3B7AC4 to 0x3B7AD8). It matches when the cutscene id is read through a
// second pointer to the actor, which mm does not have.
void FUN_003b7a80(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->flags & MONKEY_FLAGS_800) {
            self->flags &= ~MONKEY_FLAGS_800;
            CutsceneManager_Stop(self->actor.csId);
        }
        Message_CloseTextbox(play);
        self->actionFunc = FUN_00446650;
        Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_END);
        CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(83, 0x08));
    }
}
#endif

void EnMnk_MonkeyHanging_RaiseFromDunk2(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);

    if (self->unk_3C8 > 0) {
        self->unk_3D0 -= 0x215;
        self->approachPlayerRadius -= 0.01f * 2.0f / 3.0f;
        self->unk_3C8--;
    } else {
        self->unk_3C8 = 360;
        self->actionFunc = FUN_003b7a80;
        EnMnk_MonkeyHanging_SetAnim(self, MONKEY_HANGING_ANIM_FREEZE);
        Message_ContinueTextbox(play, 0x8EA);
    }
}

static void EnMnk_MonkeyHanging_MakeSplash(EnMnk* self, PlayState* play) {
    Vec3f effSpawnPos;

    Math_Vec3f_Copy(&effSpawnPos, &self->actor.focus.pos);
    effSpawnPos.y += 20.0f;
    EffectSsGSplash_Spawn(play, &effSpawnPos, &sMonkeyHangingSplashPrimColor, &sMonkeyHangingSplashEnvColor, 0, 300);
}

void EnMnk_MonkeyHanging_Dunk2(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);

    if (self->unk_3C8 > 0) {
        self->unk_3D0 += 0x215;
        self->approachPlayerRadius += 0.01f * 2.0f / 3.0f;
        self->unk_3C8--;
        if (self->unk_3C8 == 15) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_BOMB_DROP_WATER);
            EnMnk_MonkeyHanging_MakeSplash(self, play);
        }
    } else {
        self->unk_3C8 = 30;
        self->actionFunc = EnMnk_MonkeyHanging_PauseDuringDunk2;
    }
}

void EnMnk_MonkeyHanging_Dunk(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);

    if (self->unk_3C8 > 0) {
        self->unk_3D0 += 0x215;
        self->approachPlayerRadius += 0.01f * 2.0f / 3.0f;
        self->unk_3C8--;
        if (self->unk_3C8 == 15) {
            if (CutsceneManager_GetCurrentCsId() != 16) {
                Actor_PlaySfx(&self->actor, NA_SE_EV_BOMB_DROP_WATER);
            }
            EnMnk_MonkeyHanging_MakeSplash(self, play);
        }
    } else {
        self->unk_3C8 = 30;
        self->actionFunc = EnMnk_MonkeyHanging_PauseDuringDunk;
    }
}

void EnMnk_MonkeyHanging_PauseDuringDunk2(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);
    if (self->unk_3C8 > 0) {
        self->unk_3C8--;
    } else {
        self->unk_3C8 = 90;
        self->actionFunc = EnMnk_MonkeyHanging_RaiseFromDunk2;
        FUN_004b0f90(self, MONKEY_HANGING_ANIM_RISE, ANIMMODE_ONCE, -5.0f);
        self->unk_3E0 = 3;
    }
}

void EnMnk_MonkeyHanging_RaiseFromDunk(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);

    if (self->unk_3C8 > 0) {
        self->unk_3D0 -= 0x215;
        self->approachPlayerRadius -= 0.01f * 2.0f / 3.0f;
        self->unk_3C8--;
    } else {
        self->unk_3C8 = 360;
        self->actionFunc = FUN_00446650;
        EnMnk_MonkeyHanging_SetAnim(self, MONKEY_HANGING_ANIM_FREEZE);
    }
}

void EnMnk_MonkeyHanging_PauseDuringDunk(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);
    if (self->unk_3C8 > 0) {
        self->unk_3C8--;
    } else {
        self->unk_3C8 = 90;
        self->actionFunc = EnMnk_MonkeyHanging_RaiseFromDunk;
        FUN_004b0f90(self, MONKEY_HANGING_ANIM_RISE, ANIMMODE_ONCE, -5.0f);
        self->unk_3E0 = 3;
    }
}

void EnMnk_Monkey_TalkAfterSaved(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x8E5:
                Message_ContinueTextbox(play, 0x8E6);
                EnMnk_Monkey_SetAnim(self, 3);
                break;

            case 0x8E6:
                Message_ContinueTextbox(play, 0x8E7);
                EnMnk_Monkey_SetAnim(self, 5);
                break;

            case 0x8E7:
                Message_CloseTextbox(play);
                self->actionFunc = EnMnk_Monkey_WaitToTalkAfterSaved;
                EnMnk_Monkey_SetAnim(self, 0);
                break;

            default:
                break;
        }
    }
}

void func_80AB9084(EnMnk* self, PlayState* play) {
    s16 cueId = 0;

    if (SkelAnime_Update(&self->skelAnime)) {
        switch (self->cueId) {
            case 2:
                EnMnk_Monkey_SetAnim(self, 13);
                break;

            case 3:
                EnMnk_Monkey_SetAnim(self, 0);
                break;

            case 4:
                EnMnk_Monkey_SetAnim(self, 0);
                break;

            default:
                break;
        }
        SkelAnime_Update(&self->skelAnime);
        SET_WEEKEVENTREG(WEEKEVENTREG_29_80);
    }

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_106)) {
        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_106));
        cueId = play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_106)]->id;
    }

    if ((cueId == 0) && (self->animIndex != 0)) {
        EnMnk_Monkey_SetAnim(self, 0);
    } else if (self->cueId != cueId) {
        switch (cueId) {
            case 1:
                EnMnk_Monkey_ChangeAnim(self, 0, ANIMMODE_LOOP, 0.0f);
                break;

            case 2:
                EnMnk_Monkey_ChangeAnim(self, 12, ANIMMODE_ONCE, 0.0f);
                self->unk_3E0 = 6;
                break;

            case 3:
                EnMnk_Monkey_ChangeAnim(self, 11, ANIMMODE_ONCE, 0.0f);
                break;

            case 4:
                EnMnk_Monkey_ChangeAnim(self, 14, ANIMMODE_ONCE, -5.0f);
                break;

            default:
                break;
        }
        self->cueId = cueId;
    }

    if (self->animIndex == 11) {
        if ((self->skelAnime.unk_3C.GetCurFrame() >= 8.0f) && (self->skelAnime.unk_3C.GetCurFrame() < 14.0f)) {
            self->unk_3E0 = 2;
        } else {
            self->unk_3E0 = 0;
        }
        if (FUN_0022dc60(&self->skelAnime, 8.0f, 2.0f / 3.0f)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_VO_REWARD);
        }
    }
}
}
