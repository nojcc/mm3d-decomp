/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt2/z_en_trt2.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and two of MM3D's: the message
 * window closes with FUN_001d17fc, and func_80AD46F8 (static: MM3D inlines it) stops the bobbing between its heights,
 * comparing as `pos.y > home.y + 60.0f` where mm writes `home.y + 60.0f < pos.y`. func_80AD4B08 (static: MM3D
 * inlines it in func_80AD381C) returns from inside its if, where mm assigns a local in an if/else: armcc puts a
 * nop after the compare and loads the 0 late for mm's form.
 * func_80AD3530, func_80AD36EC and func_80AD38B8 call mm's EnTrt2_HasReachedPoint as FUN_00388674 (one of the game's
 * byte-identical copies of SubS_HasReachedPoint) and inline func_80AD48F8 and func_80AD49B8 (static here); they get
 * the next path with FUN_00333eb4 (mm's SubS_GetPathByIndex) and pass CutsceneManager_IsNext and
 * CutsceneManager_Queue MM3D's extra argument. func_80AD3530 times its look-around with FUN_001f7488, MM3D's
 * frame-scaled Rand_S16Offset, where mm calls Rand_S16Offset(20, 20). Kotake's sounds have SFX_FLAG folded in.
 * func_80AD3C94 inlines func_80AD4A78 (static). func_80AD4298 is at 0x371470. func_80AD4FE4 calls
 * SkelAnime_Update and skips the ground check in SCENE_20SICHITAI, as mm does.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * func_80AD3A24 waits for the end of the animation (FUN_0022dc60 with a step of 2/3, 0x246E74, and
 * SkelAnime_GetEndFrame, whose load armlink puts in place of the call, 0x246E68) where mm counts unk_3AE down, and
 * takes its next delay from FUN_001f7488 (0x246E8C). */
#include "game/actors/En_Trt2/z_en_trt2.h"

extern "C" {

void func_80AD4110(EnTrt2* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_FE8 = 0x84C;
        Message_ContinueTextbox(play, self->unk_FE8);
        self->unk_FF2 = 10;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}

void func_80AD40AC(EnTrt2* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
        self->unk_FF2 = 13;
    }
}
void func_80AD3EF0(EnTrt2* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (talkState == TEXT_STATE_DONE) {
        if (Message_ShouldAdvance(play)) {
            if ((Inventory_HasEmptyBottle() && !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_RED_POTION_FOR_KOUME)) ||
                !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_KOTAKE_BOTTLE)) {
                self->unk_FF2 = 12;
            } else {
                SET_WEEKEVENTREG(WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_WOODS);
                self->unk_FE8 = 0x88E;
                Message_StartTextbox(play, self->unk_FE8, &self->actor);
                self->unk_FF2 = 10;
            }
        }
    } else if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        self->unk_FF2 = 12;
    }
}

static void func_80AD46F8(EnTrt2* self) {
    if (self->actor.world.pos.y > (self->actor.home.pos.y + 60.0f)) {
        self->actor.velocity.y = -0.2f;
    } else if (self->actor.world.pos.y <= (self->actor.home.pos.y + 50.0f)) {
        self->actor.velocity.y = 0.2f;
    } else {
        self->actor.velocity.y = 0.0f;
    }
}

void func_80AD3A24(EnTrt2* self, PlayState* play) {
    func_80AD46F8(self);
    if (self->actor.speed > 0.05f) {
        Math_ApproachF(&self->actor.speed, 0.0f, 0.2f, 1.0f);
    } else if (FUN_0022dc60(&self->skelAnime, SkelAnime_GetEndFrame(&self->skelAnime), 2.0f / 3)) {
        self->unk_FEE = FUN_001f7488(100, 50);
        EnTrt2_ChangeAnim(&self->skelAnime, sEnTrt2AnimationInfo, TRT2_ANIM_HOVER);
        self->unk_FF2 = 4;
    }
    Actor_MoveWithGravity(&self->actor);
}

void func_80AD3CEC(EnTrt2* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    func_80AD46F8(self);
    if (self->unk_1018) {
        Message_StartTextbox(play, self->unk_FE8, &self->actor);
        self->unk_1018 = false;
    } else if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        EnTrt2_ChangeAnim(&self->skelAnime, sEnTrt2AnimationInfo, TRT2_ANIM_HOVER);
        self->unk_FF2 = 4;
    }
}

#ifdef NON_MATCHING
// func_80AD417C with func_80AD349C and func_80AD3DA4, which it inlines: 10 words off, unk_FE8 and 0x84B loaded into
// r2 and r1 the other way round. MM3D closes the window with FUN_001d17fc and still sets msgCtx.stateTimer to 4.
static void func_80AD349C(EnTrt2* self) {
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_WOODS) &&
        !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_RED_POTION_FOR_KOUME)) {
        self->unk_FE8 = 0x88F;
    } else if (self->unk_FE8 == 0) {
        self->unk_FE8 = 0x84B;
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_INJURED)) {
        self->unk_FE8 = 0x838;
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_KIOSK_EMPTY)) {
        self->unk_FE8 = 0x84D;
    } else {
        self->unk_FE8 = 0x849;
    }
}

static void func_80AD3DA4(EnTrt2* self, PlayState* play) {
    self->actor.velocity.y = 0.0f;
    Message_StartTextbox(play, self->unk_FE8, &self->actor);

    if (self->unk_FE8 == 0x838) {
        self->unk_FF2 = 11;
        return;
    } else if (self->unk_FE8 == 0x88F) {
        if (Inventory_HasEmptyBottle()) {
            self->unk_FF2 = 11;
        } else {
            self->unk_FF2 = 10;
        }
    } else {
        self->unk_FF2 = 10;
    }
}

void func_80AD417C(EnTrt2* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->unk_FE8 == 0x84B) {
            func_80AD349C(self);
            func_80AD3DA4(self, play);
        } else {
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            play->msgCtx.stateTimer = 4;
            if (self->unk_FE8 == 0x84C) {
                EnTrt2_ChangeAnim(&self->skelAnime, sEnTrt2AnimationInfo, TRT2_ANIM_HOVER);
                self->path = FUN_00333eb4(play, ENTRT2_GET_PATH_INDEX(&self->actor), ENTRT2_PATH_INDEX_NONE);
                self->unk_FF2 = 18;
            } else if (self->unk_FE8 == 0x88F) {
                self->unk_FE8 = 0x88E;
                Message_StartTextbox(play, self->unk_FE8, &self->actor);
            } else {
                self->actor.textId = 0;
                self->unk_FF2 = 15;
            }
        }
    }
}
#endif

static s32 func_80AD4B08(PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (SurfaceType_GetSceneExitIndex(&play->colCtx, player->actor.floorPoly, player->actor.floorBgId) == 0x15) {
        return true;
    }
    return false;
}

void func_80AD381C(EnTrt2* self, PlayState* play) {
    if ((CURRENT_DAY == 2) || (CURRENT_DAY == 3)) {
        if (func_80AD4B08(play) == 1) {
            self->actor.world.pos.y -= 50.0f;
            self->unk_1019 = 0;
            self->unk_FF2 = 0;
            self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
            self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        }
    } else {
        Actor_Kill(&self->actor);
    }
}

static s16 func_80AD48F8(Path* path, s32 arg1, Vec3f* arg2, f32* arg3) {
    Vec3s* points;
    f32 phi_f14;
    f32 phi_f12;

    if (path != NULL) {
        points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        points = &points[arg1];
        phi_f14 = points->x - arg2->x;
        phi_f12 = points->z - arg2->z;
    } else {
        phi_f14 = 0.0f;
        phi_f12 = 0.0f;
    }
    *arg3 = SQ(phi_f14) + SQ(phi_f12);
    return RAD_TO_BINANG(Math_Atan2F_XY(phi_f12, phi_f14));
}

static f32 func_80AD49B8(Path* path, s32 arg1, Vec3f* arg2, Vec3s* arg3) {
    s32 pad;
    Vec3f sp20;
    Vec3s* points;

    if (path != NULL) {
        points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        points = &points[arg1];

        sp20.x = points->x;
        sp20.y = points->y;
        sp20.z = points->z;
    }
    arg3->y = Math_Vec3f_Yaw(arg2, &sp20);
    arg3->x = Math_Vec3f_Pitch(arg2, &sp20);
    return sp20.y - arg2->y;
}

static void func_80AD4A78(EnTrt2* self, PlayState* play) {
    Vec3f sp34;

    sp34.x = Rand_CenteredFloat(15.0f) + self->actor.world.pos.x;
    CopyF32(&sp34.y, &self->actor.world.pos.y);
    sp34.z = Rand_CenteredFloat(15.0f) + self->actor.world.pos.z;
    Actor_SpawnFloorDustRing(play, &self->actor, &sp34, 50.0f, 0, 2.0f, 0, 0, false);
}

void func_80AD3530(EnTrt2* self, PlayState* play) {
    s16 phi_a1;
    f32 sp30;

    func_80AD46F8(self);
    if (self->path != NULL) {
        phi_a1 = func_80AD48F8(self->path, self->unk_F6C, &self->actor.world.pos, &sp30);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            phi_a1 = self->actor.wallYaw;
        }
        Math_SmoothStepToS(&self->actor.world.rot.y, phi_a1, 4, 0x3E8, 1);
        self->actor.shape.rot.y = self->actor.world.rot.y;
        if (FUN_00388674(&self->actor, self->path, self->unk_F6C)) {
            if (self->unk_F6C >= (self->path->count - 1)) {
                self->unk_F6C = 0;
            } else {
                self->unk_F6C++;
            }
        }
        Math_ApproachF(&self->actor.speed, 1.5f, 0.2f, 1.0f);
    }

    Actor_MoveWithGravity(&self->actor);

    if (DECR(self->unk_FEE) == 0) {
        self->unk_FEE = FUN_001f7488(20, 20);
        EnTrt2_ChangeAnim(&self->skelAnime, sEnTrt2AnimationInfo, TRT2_ANIM_FLY_LOOK_AROUND);
        self->unk_FF2 = 5;
    }
}

void func_80AD36EC(EnTrt2* self, PlayState* play) {
    Vec3s sp30;
    f32 sp2C;

    if (self->path != NULL) {
        sp2C = func_80AD49B8(self->path, self->unk_F6C, &self->actor.world.pos, &sp30);
        self->actor.shape.rot.y += 0x1000;
        Math_ApproachF(&self->actor.velocity.y, 0.5f, 0.2f, 1.0f);
        if (sp2C < 5.0f) {
            if (self->unk_F6C >= (self->path->count - 1)) {
                self->unk_F6C = 0;
                self->unk_1019 = 1;
                self->actor.velocity.y = 0.0f;
                self->path = FUN_00333eb4(play, self->path->additionalPathIndex, PATH_INDEX_NONE);
                CutsceneManager_Stop(self->csId);
                self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
                CutsceneManager_Queue(self->csId, 1);
                self->unk_FF2 = 0;
            } else {
                self->unk_F6C++;
            }
        }
    }
    Actor_MoveWithGravity(&self->actor);
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_KOTAKE_FLY);
    if ((self->actor.shape.rot.y >= 0x2800) && (self->actor.shape.rot.y < 0x3800)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_KOTAKE_ROLL);
    }
}

void func_80AD38B8(EnTrt2* self, PlayState* play) {
    Vec3s sp30;

    if (self->unk_1019 == 2) {
        Actor_Kill(&self->actor);
    }

    if (self->path != NULL) {
        func_80AD49B8(self->path, self->unk_F6C, &self->actor.world.pos, &sp30);
        Math_SmoothStepToS(&self->actor.world.rot.y, sp30.y, 4, 0x3E8, 1);
        self->actor.shape.rot.y = self->actor.world.rot.y;
        Math_SmoothStepToS(&self->actor.shape.rot.x, sp30.x, 4, 0x3E8, 1);
        self->actor.world.rot.x = -self->actor.shape.rot.x;
        if (FUN_00388674(&self->actor, self->path, self->unk_F6C)) {
            if (self->unk_F6C >= (self->path->count - 1)) {
                CutsceneManager_Stop(self->csId);
                self->unk_1019 = 2;
            } else {
                self->unk_F6C++;
            }
        }

        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            if (self->unk_F6C >= (self->path->count - 1)) {
                CutsceneManager_Stop(self->csId);
                self->unk_1019 = 2;
            } else {
                sp30.y = self->actor.wallYaw;
            }
        }
        Math_ApproachF(&self->actor.speed, 5.0f, 0.2f, 1.0f);
    }

    Actor_MoveWithoutGravity(&self->actor);
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_KOTAKE_FLY);
}

void func_80AD3C94(EnTrt2* self, PlayState* play) {
    if (self->actor.world.pos.y < 5.0f) {
        func_80AD4A78(self, play);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->unk_FF2 = 0xF;
        }
    }
}

void func_80AD4298(EnTrt2* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (CutsceneManager_IsNext(self->csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
        player->stateFlags1 |= PLAYER_STATE1_20;
        self->unk_FF2 = 6;
    } else {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        CutsceneManager_Queue(self->csId, 1);
    }
}

void func_80AD4FE4(EnTrt2* self, PlayState* play) {
    self->unk_3BC(self);
    sEnTrt2Actions[self->unk_FF2](self, play);
    Actor_MoveWithGravity(&self->actor);

    if (play->sceneNum != SCENE_20SICHITAI) {
        Actor_UpdateBgCheckInfo(play, &self->actor, 26.0f, 10.0f, 0.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);
    }

    Actor_SetFocus(&self->actor, 90.0f);
    SkelAnime_Update(&self->skelAnime);
}

void func_80AD3FF4(EnTrt2* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_KOTAKE_BOTTLE)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_KOTAKE_BOTTLE);
        }
        SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_RED_POTION_FOR_KOUME);
        self->actor.parent = NULL;
        self->unk_FF2 = 14;
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_KOTAKE_BOTTLE)) {
        Actor_OfferGetItem(&self->actor, play, GI_POTION_RED, 300.0f, 300.0f);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_POTION_RED_BOTTLE, 300.0f, 300.0f);
    }
}

void func_80AD3BE4(EnTrt2* self, PlayState* play) {
    s16 yawDiff = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;

    Math_ScaledStepToS(&self->unk_3C0, yawDiff, 0x190);
    Math_SmoothStepToS(&self->unk_3C0, yawDiff, 4, 0x2710, 0);
    self->actor.world.rot.y += self->unk_3C0;
    self->actor.shape.rot.y = self->actor.world.rot.y;
    if (self->actor.world.pos.y < 5.0f) {
        EnTrt2_ChangeAnim(&self->skelAnime, sEnTrt2AnimationInfo, TRT2_ANIM_FLY);
        self->unk_FF2 = 9;
    }
}
}
