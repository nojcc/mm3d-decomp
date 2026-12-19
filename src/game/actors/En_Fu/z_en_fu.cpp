/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fu/z_en_fu.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_809638F8
 * also fades a third colour MM3D keeps after the ambient colour (PlayState.unk_87C6). func_809638F8, func_80963F88,
 * func_80963258 and func_80962EBC are static (MM3D inlines them). D_80964C24 is placed at its address
 * (symbols/data.csv).
 * func_80962F10 is static (MM3D inlines it). func_80963630 sets the platform's (actor.child) freezeTimer to 15 while
 * it waits to talk (mm's 10, x1.5), and once the talk starts MM3D adds
 * Message_BombersNotebookQueueEvent(play, 22, unk_552) at the end (mm queues no notebook event here).
 * The file's data is from C: D_80964C24, the guards of EnFu_PostLimbDraw's D_80964C28 and D_80964C34 (in .bss, built
 * on first use, where mm's are { -2500.0f, 0.0f, 0.0f } and { -3500.0f, 0.0f, 0.0f }), D_80964B00, sAnimationInfo
 * (MM3D's eleven entries: animations by index, the dance at 1.5x speed with a -6 morph, and four more entries) and
 * sCylinderInit, at their addresses (symbols/data.csv); EnFu_Init, EnFu_PostLimbDraw and func_80962F4C are
 * NON_MATCHING context for it.
 * func_809622FC changes the animation through MM3D's EnFuSkeleton_ChangeAnimationByInfo (inlined): after
 * Actor_ChangeAnimationByInfo2 it sets the skeleton's unk_89 when the entry's animation is the dance (2) and clears it
 * otherwise; mm calls Actor_ChangeAnimationByInfo. EnFu_Destroy also frees the ten models (FUN_00208e4c) and the
 * skeleton (FUN_001fd148); its Collider_DestroyCylinder call is the game's `mov r0, #1` (armlink's --inline).
 */
#include "game/actors/En_Fu/z_en_fu.h"

extern "C" {

static s32 D_80964C24 = 0;

static s32 D_80964B00[] = { 300, 100, 100 };

static AnimationInfo sAnimationInfo[HONEY_DARLING_ANIM_MAX] = {
    // HONEY_DARLING_ANIM_IDLE
    { gHoneyAndDarlingIdleAnim, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, -4.0f },
    // HONEY_DARLING_ANIM_CUP_CHEEKS
    { gHoneyAndDarlingCupCheeksLoopAnim, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, -4.0f },
    // HONEY_DARLING_ANIM_HUG
    { gHoneyAndDarlingHugLoopAnim, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, -4.0f },
    // HONEY_DARLING_ANIM_GAME_DANCE
    { gHoneyAndDarlingGameDanceLoopAnim, 1.5f, 0.0f, 0.0f, ANIMMODE_LOOP, -6.0f },
    // HONEY_DARLING_ANIM_HOLD_HANDS_MORPH
    { gHoneyAndDarlingHoldHandsLoopAnim, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, -8.0f },
    // HONEY_DARLING_ANIM_HOLD_HANDS
    { gHoneyAndDarlingHoldHandsLoopAnim, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, 0.0f },
    // HONEY_DARLING_ANIM_SURPRISE
    { gHoneyAndDarlingSurpiseAnim, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, 0.0f },
    // HONEY_DARLING_ANIM_7
    { HONEY_DARLING_OBJ_ANIM_6, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, 0.0f },
    // HONEY_DARLING_ANIM_8
    { gHoneyAndDarlingHoldHandsLoopAnim, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP, -4.0f },
    // HONEY_DARLING_ANIM_9
    { HONEY_DARLING_OBJ_ANIM_7, 1.0f, 0.0f, 0.0f, ANIMMODE_ONCE, -4.0f },
    // HONEY_DARLING_ANIM_10
    { gHoneyAndDarlingGameDanceLoopAnim, 1.5f, 0.0f, 0.0f, ANIMMODE_LOOP, -6.0f },
};

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_HIT0,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 20, 50, 0, { 0, 0, 0 } },
};

static void EnFuSkeleton_ChangeAnimationByInfo(EnFuSkeleton* skeleton, AnimationInfo* animationInfo, s32 animIndex) {
    Actor_ChangeAnimationByInfo2(&skeleton->skelAnime, animationInfo, animIndex);
    if (animationInfo->animation != gHoneyAndDarlingGameDanceLoopAnim) {
        skeleton->unk_89 = false;
    } else {
        skeleton->unk_89 = true;
    }
}

void func_809622FC(EnFu* self) {
    EnFuSkeleton_ChangeAnimationByInfo(&self->skeleton, sAnimationInfo, HONEY_DARLING_ANIM_CUP_CHEEKS);
    self->actionFunc = func_80962340;
}

#ifdef NON_MATCHING
static void func_809619D0(EnFu* self, PlayState* play) {
    s32 i;
    Path* path = &play->setupPathList[ENFU_GET_PATH_INDEX(&self->actor)];

    switch (CURRENT_DAY) {
        case 1:
            self->unk_542 = 2;
            self->unk_544 = ACTOR_EN_FU_MATO;
            break;

        case 2:
            self->unk_542 = 1;
            self->unk_544 = ACTOR_EN_FU_KAGO;
            break;

        case 3:
            self->unk_542 = 0;
            self->unk_544 = ACTOR_EN_FU_MATO;
            break;

        default:
            self->unk_544 = ACTOR_EN_FU_MATO;
            self->unk_542 = 2;
            break;
    }

    for (i = 0; i < self->unk_542; i++) {
        path = &play->setupPathList[path->additionalPathIndex];
    }

    self->unk_520 = path->count;
    self->pathPoints = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    func_809616E0(self, play);
}

// Context: places sCylinderInit, and sets up what the rest of the file reads. Not compared yet; MM3D's form is written
// from the game's bytes: the skeleton by FUN_00222064 (27 limbs, SkelJoint tables), ten models of object 135 by
// FUN_00203a30, func_809622FC and func_809619D0 inlined, and FUN_005f2988(play->unk_CCC4) at the end.
void EnFu_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnFu* self = (EnFu*)thisx;
    Actor* fuKaiten = play->actorCtx.actorLists[ACTORCAT_BG].head;

    while (fuKaiten != NULL) {
        if (fuKaiten->id == ACTOR_BG_FU_KAITEN) {
            self->actor.child = fuKaiten;
            break;
        }
        fuKaiten = fuKaiten->next;
    }

    if (fuKaiten != NULL) {
        s32 i;

        ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 36.0f);
        FUN_00222064(&self->actor, play, &self->skeleton.skelAnime, 0, 0, (s32)self->jointTable, (s32)self->morphTable,
                     HONEY_AND_DARLING_LIMB_MAX);
        for (i = 0; i < ARRAY_COUNT(self->models); i++) {
            self->models[i] = FUN_00203a30(&self->actor, play, 135, 1, 1);
        }
        Collider_InitCylinder(play, &self->collider);
        Collider_SetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
        self->actor.colChkInfo.mass = MASS_IMMOVABLE;
        Actor_SetScale(&self->actor, 0.01f);
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.gravity = -0.2f;
        self->actor.shape.rot.y += 0x4000;
        self->actor.world.rot = self->actor.shape.rot;
        self->unk_546 = 0;
        self->unk_54A = 1;
        self->unk_54C = 0;
        self->unk_53C = 0;
        self->unk_53E = 0;
        self->unk_540 = 0;
        self->unk_54E = 0;
        self->unk_550 = 0;
        func_809622FC(self);
        self->actor.attentionRangeType = ATTENTION_RANGE_6;
        func_809619D0(self, play);
        if (CURRENT_DAY == 2) {
            Vec3f sp40 = self->actor.child->home.pos;

            self->unk_2D4 =
                (BgFuMizu*)Actor_Spawn(&play->actorCtx, play, ACTOR_BG_FU_MIZU, sp40.x, sp40.y, sp40.z, 0, 0, 0, 0, 1);
        } else {
            self->unk_2D4 = NULL;
        }
        FUN_005f2988(play->unk_CCC4);
    }
}
#endif

void EnFu_Destroy(Actor* thisx, PlayState* play) {
    EnFu* self = (EnFu*)thisx;
    s32 i;

    CLEAR_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_WAIT);
    CLEAR_WEEKEVENTREG(WEEKEVENTREG_08_01);
    Collider_DestroyCylinder(play, &self->collider);
    for (i = 0; i < ARRAY_COUNT(self->models); i++) {
        FUN_00208e4c(&self->models[i]);
    }
    FUN_001fd148(&self->skeleton.skelAnime);
}

static s32 func_809638F8(PlayState* play) {
    s32 ret = true;

    if (play->adjLight1Color[0] > 17) {
        play->adjLight1Color[0] -= 17;
        ret = false;
    } else {
        play->adjLight1Color[0] = 0;
    }

    if (play->adjLight1Color[1] > 17) {
        play->adjLight1Color[1] -= 17;
        ret = false;
    } else {
        play->adjLight1Color[1] = 0;
    }

    if (play->adjLight1Color[2] > 17) {
        play->adjLight1Color[2] -= 17;
        ret = false;
    } else {
        play->adjLight1Color[2] = 0;
    }

    if (play->adjAmbientColor[0] > 17) {
        play->adjAmbientColor[0] -= 17;
        ret = false;
    } else {
        play->adjAmbientColor[0] = 0;
    }

    if (play->adjAmbientColor[1] > 17) {
        play->adjAmbientColor[1] -= 17;
        ret = false;
    } else {
        play->adjAmbientColor[1] = 0;
    }

    if (play->adjAmbientColor[2] > 17) {
        play->adjAmbientColor[2] -= 17;
        ret = false;
    } else {
        play->adjAmbientColor[2] = 0;
    }

    if (play->unk_87C6[0] > 17) {
        play->unk_87C6[0] -= 17;
        ret = false;
    } else {
        play->unk_87C6[0] = 0;
    }

    if (play->unk_87C6[1] > 17) {
        play->unk_87C6[1] -= 17;
        ret = false;
    } else {
        play->unk_87C6[1] = 0;
    }

    if (play->unk_87C6[2] > 17) {
        play->unk_87C6[2] -= 17;
        ret = false;
    } else {
        play->unk_87C6[2] = 0;
    }
    return ret;
}

static void func_80963F88(EnFu* self, PlayState* play) {
    if (self->unk_542 == 1) {
        Camera_ChangeSetting(play->cameraPtrs[CAM_ID_MAIN], CAM_SET_HONEY_AND_DARLING_2);
        play->unk_C533 = 0;
    } else if (self->unk_542 == 2) {
        play->unk_C532 = 0;
        Camera_ChangeSetting(play->cameraPtrs[CAM_ID_MAIN], CAM_SET_HONEY_AND_DARLING_2);
    }
}

static void func_80963258(EnFu* self) {
    self->actionFunc = func_8096326C;
}

static void func_80962EBC(EnFu* self, PlayState* play) {
    if (self->unk_542 != 0) {
        if (self->actor.csId != CS_ID_NONE) {
            Camera_ChangeActorCsCamIndex(play->cameraPtrs[CAM_ID_MAIN],
                                         CutsceneManager_GetCutsceneEntry(self->actor.csId)->csCamId);
        }
    }
}

#ifdef NON_MATCHING
// About 59 words off: armcc gives gCommonData r6 and play r8 where the game has play in r6, gCommonData in r7 and the
// 0x287E message id in r8, and it reaches the minigame timer through gCommonData where the game loads its address
// from the pool. MM3D first sends the player home on the third night (message 0x1886, FUN_002b5054) unless the game
// is on (unk_54A 2) or a cutscene plays. The game inlines func_809628BC here (it also has it at 0x3CE864); this file
// calls it.
void func_80962340(EnFu* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((gCommonData.save.day == 3) && ((CURRENT_TIME < CLOCK_TIME(6, 0)) || (CURRENT_TIME >= CLOCK_TIME(18, 0))) &&
        (self->unk_54A != 2) && !Play_InCsMode(play)) {
        Player_SetCsActionWithHaltedActors(play, &self->actor, 7);
        Message_StartTextbox(play, 0x1886, NULL);
        self->actionFunc = FUN_002b5054;
        return;
    }

    if (self->unk_54A == 2) {
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (self->unk_54A == 2) {
            if (self->unk_552 == 0x287D) {
                if (GET_PLAYER_FORM == PLAYER_FORM_DEKU) {
                    Message_StartTextbox(play, 0x287E, &self->actor);
                    self->unk_552 = 0x287E;
                } else if ((CURRENT_DAY == 3) && CHECK_WEEKEVENTREG(WEEKEVENTREG_22_10) &&
                           CHECK_WEEKEVENTREG(WEEKEVENTREG_22_20)) {
                    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_22_40)) {
                        Message_StartTextbox(play, 0x2883, &self->actor);
                        self->unk_552 = 0x2883;
                    } else {
                        Message_StartTextbox(play, 0x2880, &self->actor);
                        self->unk_552 = 0x2880;
                    }
                } else {
                    Message_StartTextbox(play, 0x287E, &self->actor);
                    self->unk_552 = 0x287E;
                }
            } else if ((gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2] <= SECONDS_TO_TIMER(0)) &&
                       (self->unk_552 != 0x2888)) {
                Message_StartTextbox(play, 0x2886, &self->actor);
                self->unk_552 = 0x2886;
            } else {
                Message_StartTextbox(play, 0x2889, &self->actor);
                self->unk_552 = 0x2889;
            }
            self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            player->stateFlags1 &= ~PLAYER_STATE1_20;
            self->unk_54A = 1;
        } else {
            Message_StartTextbox(play, 0x283C, &self->actor);
            self->unk_552 = 0x283C;
        }
        func_809628BC(self);
    } else if (self->unk_54A == 2) {
        Actor_OfferTalk(&self->actor, play, 500.0f);
    } else {
        Actor_OfferTalk(&self->actor, play, 110.0f);
    }
    Math_SmoothStepToS(&self->actor.shape.rot.y, BINANG_SUB(self->actor.child->shape.rot.y, 0x4000), 10, 3000, 0x64);
}
#endif

void func_80963350(EnFu* self, PlayState* play) {
    BgFuKaiten* fuKaiten = (BgFuKaiten*)self->actor.child;

    if ((self->unk_54A == 0) &&
        (((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) ||
         ((Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) && (play->msgCtx.stateTimer == 1)))) {
        Message_CloseTextbox(play);
        self->unk_54A = 2;
        D_80964C24 = 1;
    }

    if ((self->unk_54A == 3) && !play->perfectLettersOn) {
        self->unk_54A = 2;
        D_80964C24 = 1;
    }

    if ((fuKaiten->rotationSpeed != 0) || (fuKaiten->bounceSpeed != 0) || (fuKaiten->bounceHeight > 0.0f) ||
        !func_809638F8(play)) {
        Math_SmoothStepToS(&fuKaiten->rotationSpeed, 0, 10, 10, 5);
        Math_SmoothStepToS(&fuKaiten->bounceSpeed, 0, 10, 15, 5);
        Math_SmoothStepToF(&fuKaiten->bounceHeight, 0.0f, 0.1f, 1.0f, 1.0f);
        Math_SmoothStepToF(&fuKaiten->elevation, 0.0f, 0.1f, 1.0f, 1.0f);
        func_80962EBC(self, play);
    } else if (D_80964C24 == 1) {
        D_80964C24 = 0;
        fuKaiten->bounce = 0;
        func_80963F88(self, play);
        play->isOverrideInputOn = true;
        func_80963258(self);
    }
}

static void func_80962F10(EnFu* self) {
    self->unk_548 = 0;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    SET_WEEKEVENTREG(WEEKEVENTREG_08_01);
    self->actionFunc = func_80962F4C;
}

void func_80962BCC(EnFu* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    BgFuKaiten* fuKaiten = (BgFuKaiten*)self->actor.child;

    if ((fuKaiten->rotationSpeed < 100) || (fuKaiten->bounceHeight < 30.0f) || (fuKaiten->bounceSpeed < 600)) {
        Math_SmoothStepToS(&fuKaiten->rotationSpeed, 100, 10, 5, 5);
        Math_SmoothStepToS(&fuKaiten->bounceSpeed, 600, 20, 10, 10);
        Math_SmoothStepToF(&fuKaiten->elevation, 10.0f, 0.1f, 1.0f, 1.0f);
        Math_SmoothStepToF(&fuKaiten->bounceHeight, 30.0f, 0.1f, 1.0f, 1.0f);
        return;
    }

    Audio_PlaySfx(NA_SE_SY_FOUND);
    player->stateFlags1 &= ~PLAYER_STATE1_20;
    player->stateFlags3 |= PLAYER_STATE3_400000;
    Interface_StartTimer(TIMER_ID_MINIGAME_2, 60);

    if (self->unk_546 == 1) {
        func_809616E0(self, play);
    } else {
        self->unk_546 = 1;
    }

    play->unk_C533 = 30;
    func_80962F10(self);
}

void func_80962D60(EnFu* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    BgFuKaiten* fuKaiten = (BgFuKaiten*)self->actor.child;

    if ((fuKaiten->rotationSpeed < 100) || (fuKaiten->bounceHeight < 40.0f) || (fuKaiten->bounceSpeed < 600)) {
        Math_SmoothStepToS(&fuKaiten->rotationSpeed, 100, 10, 5, 5);
        Math_SmoothStepToS(&fuKaiten->bounceSpeed, 600, 20, 10, 10);
        Math_SmoothStepToF(&fuKaiten->bounceHeight, 40.0f, 0.1f, 1.0f, 1.0f);
        return;
    }

    Audio_PlaySfx(NA_SE_SY_FOUND);
    player->stateFlags1 &= ~PLAYER_STATE1_20;
    player->stateFlags3 |= PLAYER_STATE3_400000;
    Interface_StartTimer(TIMER_ID_MINIGAME_2, 60);

    if (self->unk_546 == 1) {
        func_809616E0(self, play);
    } else {
        self->unk_546 = 1;
    }

    play->unk_C532 = 30;
    func_80962F10(self);
}

void func_80963630(EnFu* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_22_10) && CHECK_WEEKEVENTREG(WEEKEVENTREG_22_20) && (CURRENT_DAY == 3) &&
            (GET_PLAYER_FORM == PLAYER_FORM_HUMAN)) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_22_40)) {
                Message_StartTextbox(play, 0x2884, &self->actor);
                self->unk_552 = 0x2884;
            } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_HONEY_AND_DARLING_HEART_PIECE)) {
                SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_HONEY_AND_DARLING_HEART_PIECE);
                Message_StartTextbox(play, 0x2882, &self->actor);
                self->unk_552 = 0x2882;
            } else {
                Message_StartTextbox(play, 0x2881, &self->actor);
                self->unk_552 = 0x2881;
            }
        } else {
            Message_StartTextbox(play, 0x287F, &self->actor);
            self->unk_552 = 0x287F;
        }

        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actor.child->freezeTimer = 0;
        func_809628BC(self);

        if (GET_PLAYER_FORM == PLAYER_FORM_HUMAN) {
            switch (CURRENT_DAY) {
                case 1:
                    SET_WEEKEVENTREG(WEEKEVENTREG_22_10);
                    break;

                case 2:
                    SET_WEEKEVENTREG(WEEKEVENTREG_22_20);
                    break;

                case 3:
                    SET_WEEKEVENTREG(WEEKEVENTREG_22_40);
                    break;

                default:
                    break;
            }
        }
        player->stateFlags1 &= ~PLAYER_STATE1_20;
        Message_BombersNotebookQueueEvent(play, 22, self->unk_552);
    } else {
        self->actor.child->freezeTimer = 15;
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 500.0f, PLAYER_IA_MINUS1);
    }
}

#ifdef NON_MATCHING
// 10 words off: before each head's yaw (FUN_00226120) the game loads the angle into r1 and moves mtx into r0 first;
// armcc loads it into r0 after. MM3D turns the heads (and limbs 10 and 18 with half their pitch) on the limb's own
// matrix (FUN_0021e974, FUN_0022ae28, FUN_00226120) about the limb's origin, where mm translates to a pivot and back
// around Matrix_RotateXS, Matrix_RotateZS and Matrix_RotateYS.
s32 EnFu_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnFu* self = (EnFu*)thisx;

    switch (limbIndex) {
        case HONEY_AND_DARLING_LIMB_10:
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_524[1] / 2));
            break;

        case HONEY_AND_DARLING_LIMB_MAN_HEAD:
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_524[1] / 2));
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_524[0]));
            FUN_00226120(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_524[2]));
            break;

        case HONEY_AND_DARLING_LIMB_18:
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_52A[1] / 2));
            break;

        case HONEY_AND_DARLING_LIMB_WOMAN_HEAD:
            FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_52A[1] / 2));
            FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_52A[0]));
            FUN_00226120(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_52A[2]));
            break;

        default:
            break;
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// Context: places the two guards. 13 words off (9 once linked: the guard calls are 2 words each): the game keeps mtx
// in r4, the actor in r5 and limbIndex in r6, armcc the actor in r4, limbIndex in r5 and mtx in r6. MM3D's statics
// are zero vectors built on first use (mm's { -2500.0f, 0.0f, 0.0f } and { -3500.0f, 0.0f, 0.0f } constants), and it
// multiplies them by the limb's matrix (FUN_00224540) where mm uses the matrix stack.
void EnFu_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    static Vec3fCtor D_80964C28(0.0f, 0.0f, 0.0f);
    static Vec3fCtor D_80964C34(0.0f, 0.0f, 0.0f);
    EnFu* self = (EnFu*)thisx;

    if (limbIndex == HONEY_AND_DARLING_LIMB_MAN_HEAD) {
        FUN_00224540(&self->unk_508, mtx, &D_80964C28);
    } else if (limbIndex == HONEY_AND_DARLING_LIMB_WOMAN_HEAD) {
        FUN_00224540(&self->unk_514, mtx, &D_80964C34);
    }
}
#endif

#ifdef NON_MATCHING
static s32 func_80961D10(EnFu* self) {
    if ((self->collider.base.acFlags & AC_HIT) && (self->unk_542 == 0)) {
        return true;
    }

    if ((self->collider.base.ocFlags1 & OC1_HIT) && (self->unk_542 == 2)) {
        Actor* actor = self->collider.base.oc;

        if (actor->id == ACTOR_EN_BOM_CHU) {
            return true;
        }
    }

    return false;
}

static void func_80961E88(PlayState* play) {
    Actor* explosive = play->actorCtx.actorLists[ACTORCAT_EXPLOSIVES].head;
    Actor* item;

    while (explosive != NULL) {
        Actor_Kill(explosive);
        explosive = explosive->next;
    }

    item = play->actorCtx.actorLists[ACTORCAT_ITEMACTION].head;
    while (item != NULL) {
        if (item->id == 15) {
            Actor_Kill(item);
        }
        item = item->next;
    }
}

static void func_809632D0(EnFu* self) {
    if (GET_PLAYER_FORM == PLAYER_FORM_DEKU) {
        Interface_SetHudVisibility(HUD_VISIBILITY_ALL);
    }

    CLEAR_WEEKEVENTREG(WEEKEVENTREG_08_01);

    if (self->unk_2D4 != NULL) {
        BgFuMizu* mizu = self->unk_2D4;

        mizu->unk_160 = 0;
    }

    self->actionFunc = func_80963350;
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
}

// Context: places D_80964B00. 123 words off when last compared (run 10): the game holds &timerCurTimes[MINIGAME_2] in
// r9 across the function where armcc addresses it from the save context's base, so registers differ throughout.
// MM3D's edits: after the 0x288B textbox it changes to animation 9 and sets unk_2D9; func_80961E88 also kills the
// ITEMACTION actors with id 15; the end textbox is 0x2888 while the timer is above zero (mm: 0x2885 at zero).
void func_80962F4C(EnFu* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    BgFuKaiten* fuKaiten = (BgFuKaiten*)self->actor.child;

    switch (self->unk_542) {
        case 0:
            if (GET_PLAYER_FORM == PLAYER_FORM_HUMAN) {
                player->stateFlags3 |= PLAYER_STATE3_400;
            }
            break;

        case 1:
            play->unk_C533 = 30;
            break;

        case 2:
            play->unk_C532 = 30;
            break;

        default:
            break;
    }

    if (gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2] < SECONDS_TO_TIMER(20)) {
        s16 val = D_80964B00[self->unk_542] + 200;

        Math_SmoothStepToS(&fuKaiten->rotationSpeed, val, 10, 5, 5);
    } else if (gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2] < SECONDS_TO_TIMER(40)) {
        s16 val = D_80964B00[self->unk_542] + 100;

        Math_SmoothStepToS(&fuKaiten->rotationSpeed, val, 10, 5, 5);
    }

    if (func_80961D10(self)) {
        Message_StartTextbox(play, 0x288B, &self->actor);
        EnFuSkeleton_ChangeAnimationByInfo(&self->skeleton, sAnimationInfo, HONEY_DARLING_ANIM_9);
    }

    if ((!DynaPolyActor_IsPlayerAbove((DynaPolyActor*)self->actor.child) &&
         (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) ||
        (gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2] <= SECONDS_TO_TIMER(0)) || (self->unk_548 == self->unk_54C)) {
        player->stateFlags3 &= ~PLAYER_STATE3_400000;
        func_80961E88(play);
        player->stateFlags1 |= PLAYER_STATE1_20;
        if (self->unk_548 < self->unk_54C) {
            if (gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2] > SECONDS_TO_TIMER(0)) {
                Message_StartTextbox(play, 0x2888, &self->actor);
                self->unk_552 = 0x2888;
            } else {
                Message_StartTextbox(play, 0x2885, &self->actor);
                self->unk_552 = 0x2885;
            }
            FUN_003db6a8();
            gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2] = SECONDS_TO_TIMER(0);
            gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_STOP;
            self->unk_548 = 0;
            func_809632D0(self);
        } else {
            self->unk_548 = 0;
            FUN_003db6a8();
            gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2] = SECONDS_TO_TIMER(0);
            gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_STOP;
            Audio_PlayFanfare(0x1000022, 1);
            FUN_002d3304(play, 1);
            self->unk_54A = 3;
            func_809632D0(self);
        }
    }
    func_80962EBC(self, play);
}
#endif
}
