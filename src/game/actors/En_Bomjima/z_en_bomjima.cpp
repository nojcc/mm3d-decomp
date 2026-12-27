/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjima/z_en_bomjima.c.
 * `this` is `self` in C++ as in zeldaret/oot3d; func_80BFE524, func_80BFE65C and func_80BFF120 are static here
 * because MM3D inlines them. mm's file-level D_80C009F0 and D_80C009F4 are play->D_80C009F0 and play->D_80C009F4
 * (MM3D keeps them in PlayState). CutsceneManager_Queue and CutsceneManager_IsNext take MM3D's second argument.
 * MM3D's differences:
 * - func_80BFF120: cutsceneTimer 45 (mm's 30, scaled by 3 / 2).
 * - func_80BFFE48: the second jump (unk_2E4 4) uses MM3D's animation 20 (mm's ENBOMJIMA_ANIM_JUMP), and the
 *   function sets unk_BD2 at its end.
 * - func_80BFFF54: unk_290 turns toward unk_2DC only when unk_2E4 is not 4; unk_2C2 is set to 8 (mm's
 *   Rand_S16Offset(5, 5)); the animation-end tests are FUN_0022dc60 at animEndFrame (mm's curFrame >= animEndFrame);
 *   animation 20 plays NA_SE_EV_BOMBERS_LAND at frame 16, or NA_SE_EV_HUMAN_BOUND at frame 23 and sets
 *   D_80C009F4 to 2 (mm's: NA_SE_EV_HUMAN_BOUND at frame 7 of ENBOMJIMA_ANIM_DAZED while D_80C009F4 is 1);
 *   unk_2C0 is set to 15 (mm's 10).
 * - EnBomjima_Init builds the skeleton from the object's archive (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex
 *   and FUN_004c3b88, with animation 18, mm's gBomberIdleAnim; the archive is kept at 0x96C) where mm calls
 *   SkelAnime_InitFlex, sets bit 3 of the actor's unk_020[0] through its Actor parameter, sets up the face
 *   animations at 0x974, sets attentionRangeType after reading the params (mm sets it before), and, when it does
 *   not kill the actor, clears unk_BD3. func_80BFFCFC is static: MM3D inlines it.
 */
#include "game/actors/En_Bomjima/z_en_bomjima.h"

extern "C" {

#ifdef NON_MATCHING
// EnBomjima_Update with func_80BFE524, which it inlines: 12 words off, the registers of the actor's second copy and
// of play swapped (r7 and r8).
static void func_80BFE524(EnBomjima* self) {
    if ((self->animIndex == ENBOMJIMA_ANIM_WALK) &&
        (FUN_004cfac0(&self->skelAnime, 9.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 10.0f, 2.0f / 3) ||
         FUN_004cfac0(&self->skelAnime, 17.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 18.0f, 2.0f / 3))) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_BOMBERS_WALK);
    }

    if ((self->animIndex == ENBOMJIMA_ANIM_RUN) &&
        (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 2.0f, 2.0f / 3) ||
         FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3))) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_BOMBERS_WALK);
    }

    if ((self->animIndex == ENBOMJIMA_ANIM_JUMP) && FUN_004cfac0(&self->skelAnime, 15.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_BOMBERS_LAND);
    }

    if ((self->animIndex == ENBOMJIMA_ANIM_SURPRISE) && FUN_004cfac0(&self->skelAnime, 8.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_BOMBERS_LAND);
    }
}

// MM3D's: the flag at 0xBD2 cleared first, the blink's interval scaled to 30 frames a second, no culling distance,
// and the ground check skipped while the actor rests weightless on the ground.
void EnBomjima_Update(Actor* thisx, PlayState* play) {
    EnBomjima* self = (EnBomjima*)thisx;

    self->unk_BD2 = false;

    if (self->unk_2BE != 0) {
        self->unk_2BE--;
    }

    if (self->unk_2C2 != 0) {
        self->unk_2C2--;
    }

    if (self->unk_2C0 != 0) {
        self->unk_2C0--;
    }

    if (self->unk_2C6 != 0) {
        self->unk_2C6--;
    }

    if (self->cutsceneTimer != 0) {
        self->cutsceneTimer--;
    }

    FUN_004cfab0(&self->skelAnime);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    func_80BFE524(self);
    Actor_SetFocus(thisx, 20.0f);
    self->actionFunc(self, play);
    Actor_MoveWithGravity(thisx);
    Math_SmoothStepToS(&self->unk_28A, self->unk_290, 1, 0x1388, 0);
    Math_SmoothStepToS(&self->unk_288, self->unk_28E, 1, 0x3E8, 0);
    Math_SmoothStepToS(&self->unk_294, self->unk_29A, 1, 0x3E8, 0);

    if (self->unk_2E2 != 0) {
        self->unk_2E2--;
    }
    if (self->unk_2E2 == 0) {
        self->unk_2E0++;
        if (self->unk_2E0 > 2) {
            self->unk_2E0 = 0;
            self->unk_2E2 = (TRUNCF_BINANG(Rand_ZeroFloat(60.0f)) + 20) * 3.0f * 0.5f + 0.5f;
        }
    }

    if (!self->unk_BD2 && self->unk_BD3 && (self->actor.gravity == 0.0f)) {
        self->actor.gravity = 0.0f;
    } else {
        Actor_UpdateBgCheckInfo(play, &self->actor, 20.0f, 20.0f, 50.0f,
                                UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_8 |
                                    UPDBGCHECKINFO_FLAG_10);
        self->unk_BD3 = true;
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->actor.gravity = 0.0f;
            self->actor.velocity.y = 0.0f;
        } else if (self->unk_BD2) {
            self->actor.gravity = -3.0f;
        }
    }
    Collider_UpdateCylinder(thisx, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
#endif

typedef enum EnBomjimaAction {
    /* 0 */ EN_BOMJIMA_ACTION_0,
    /* 1 */ EN_BOMJIMA_ACTION_1,
    /* 2 */ EN_BOMJIMA_ACTION_2,
    /* 3 */ EN_BOMJIMA_ACTION_3,
    /* 4 */ EN_BOMJIMA_ACTION_4,
    /* 5 */ EN_BOMJIMA_ACTION_5,
    /* 6 */ EN_BOMJIMA_ACTION_6,
    /* 7 */ EN_BOMJIMA_ACTION_7
} EnBomjimaAction;

static void func_80BFE65C(EnBomjima* self) {
    self->unk_2BC = 0;
    self->unk_2C0 = 0;
    self->unk_2BE = 0;
    self->unk_2A2 = 0;
    self->unk_290 = 0;
    self->unk_29A = 0;
}

static void func_80BFF120(EnBomjima* self) {
    func_80BFE65C(self);
    self->cutsceneTimer = 45;
    EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_SURPRISE, 1.0f);
    self->cutsceneEnded = false;
    self->action = EN_BOMJIMA_ACTION_2;
    self->actionFunc = func_80BFF174;
}

static void func_80BFFCFC(EnBomjima* self) {
    func_80BFE65C(self);
    EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_RUN, 1.0f);
    self->action = EN_BOMJIMA_ACTION_6;
    self->actionFunc = func_80BFFD48;
}

#ifdef NON_MATCHING
// About 10 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void EnBomjima_Init(Actor* thisx, PlayState* play) {
    EnBomjima* self = (EnBomjima*)thisx;
    s32 csId;
    s32 i;

    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 19.0f);
    self->actor.gravity = -3.0f;
    self->zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 BOMBER_ANIM_IDLE, self->jointTable, self->morphTable, OBJECT_CS_LIMB_MAX);
    self->actor.unk_020[0] |= 8;
    SkelAnime_SetFaceAnimations(self->faceAnims, &self->skelAnime, 0, 1, -1);
    Collider_InitAndSetCylinder(play, &self->collider, thisx, &sEnBomjimaCylinderInit);
    CLEAR_WEEKEVENTREG(WEEKEVENTREG_83_04);
    self->unk_2E6 = ENBOMJIMA_GET_F0(thisx);
    self->unk_2E4 = ENBOMJIMA_GET_F(thisx);
    self->actor.attentionRangeType = ATTENTION_RANGE_0;
    Actor_SetScale(thisx, 0.01f);

    if (self->unk_2E6 == 0) {
        csId = self->actor.csId;
        i = 0;

        while (csId != CS_ID_NONE) {
            // clang-format off
            self->csIdList[i] = csId; csId = CutsceneManager_GetAdditionalCsId(csId);
            // clang-format on
            i++;
        }

        self->actionFunc = func_80BFEA94;
    } else if (self->unk_2E6 == 2) {
        func_80BFFCFC(self);
    }

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_75_40) || CHECK_WEEKEVENTREG(WEEKEVENTREG_73_10) ||
        CHECK_WEEKEVENTREG(WEEKEVENTREG_85_02)) {
        Actor_Kill(thisx);
        return;
    }
    self->unk_BD3 = false;
}
#endif

void func_80BFF03C(EnBomjima* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->csIdList[0], 1);
    } else if (!CutsceneManager_IsNext(self->csIdList[0], 0)) {
        CutsceneManager_Queue(self->csIdList[0], 1);
    } else {
        player->stateFlags1 &= ~PLAYER_STATE1_20;
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_83_04);
        self->actor.world.rot.y = Camera_GetCamDirYaw(GET_ACTIVE_CAM(play));
        self->unk_2DC = Camera_GetCamDirYaw(GET_ACTIVE_CAM(play));
        CutsceneManager_StartWithPlayerCs(self->csIdList[0], &self->actor);
        func_80BFF120(self);
    }
}

void func_80BFFB40(EnBomjima* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_JUMP, 1.0f);
        play->D_80C009F0 = 100;
        self->unk_2DC = 0;
        self->actionFunc = func_80BFFBC4;
    }
}

void func_80BFFE48(EnBomjima* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.world.rot.y, self->unk_2DC, 1, 0x1388, 0);
    Math_ApproachF(&self->actor.world.pos.x, self->unk_2A4.x, 0.3f, 4.0f);
    Math_ApproachF(&self->actor.world.pos.z, self->unk_2A4.z, 0.3f, 4.0f);

    if (play->D_80C009F0 >= 100) {
        if (self->unk_2E4 != 4) {
            EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_JUMP, 1.0f);
            self->unk_2DC = 0;
            func_80BFE65C(self);
            self->actionFunc = func_80BFFF54;
        } else {
            Math_SmoothStepToS(&self->unk_290, 10000, 1, 0x1388, 0);
            if (play->D_80C009F0 >= 103) {
                self->unk_2DC = 0;
                EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_20, 1.0f);
                func_80BFE65C(self);
                self->actionFunc = func_80BFFF54;
            }
        }
    }
    self->unk_BD2 = true;
}

void func_80BFFF54(EnBomjima* self, PlayState* play) {
    if (self->unk_2E4 != 4) {
        Math_SmoothStepToS(&self->unk_290, self->unk_2DC, 1, 0x1388, 0);
    }

    if ((play->D_80C009F4 != 0) && (self->unk_2C2 == 0)) {
        self->unk_2C2 = 8;
    }

    if (self->unk_2C2 == 1) {
        self->unk_2DC = -10000;
    }

    if (self->unk_2E4 != 4) {
        if ((self->animIndex != ENBOMJIMA_ANIM_IDLE) && FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
            play->D_80C009F0++;
            EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_IDLE, 1.0f);
        }
    } else if ((self->animIndex != ENBOMJIMA_ANIM_DAZED) &&
               FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
        EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_DAZED, 1.0f);
        play->D_80C009F4 = 1;
    }

    if (self->animIndex == ENBOMJIMA_ANIM_20) {
        if (FUN_004cfac0(&self->skelAnime, 16.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_BOMBERS_LAND);
        } else if (FUN_004cfac0(&self->skelAnime, 23.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_HUMAN_BOUND);
            play->D_80C009F4 = 2;
        }
    }

    if (self->animIndex == ENBOMJIMA_ANIM_DAZED) {
        if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3) && (self->unk_2C0 == 0)) {
            self->unk_2C0 = 15;
        }

        if (self->unk_2C0 == 1) {
            play->D_80C009F0++;
        }
    }
}
}
