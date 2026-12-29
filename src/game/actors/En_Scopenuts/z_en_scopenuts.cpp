/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Scopenuts/z_en_scopenuts.c.
 * `this` is `self` in C++ as in zeldaret/oot3d; func_80BCC448 and func_80BCAD64 are static here because MM3D inlines
 * them. Case 1 of func_80BCAD64 stores x and z before y in MM3D. func_80BCAF0C (static, inlined) takes play and
 * queues the Bombers' Notebook events 0x98 and 0x99 when the Heart Piece was given; func_80BCB6D0 closes the
 * message window with FUN_001d17fc, changes the animation with FUN_00315444 and the index it has just set,
 * returns after that change, and sets unk_328 before the text id on a cancel.
 * func_80BCABF0 is static because MM3D inlines it. func_80BCBC60 computes sp24 before stepping unk_340 (mm after),
 * steps unk_340 by unk_34C scaled by 2 / 3 and rounded, spawns its dust every 6 frames where mm's every 4
 * (`unk_370 % 6`, mm's `unk_370 & 3`, for 30 frames a second) and calls FUN_0049a2e8, mm's func_800B14D4.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Scopenuts/z_en_scopenuts.h"

extern "C" {

#ifdef NON_MATCHING
static f32 func_80BCC448(Path* path, s32 arg1, Vec3f* arg2, Vec3s* arg3) {
    Vec3s* points;
    Vec3f sp20;

    if (path != NULL) {
        points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        points = &points[arg1];
        sp20.x = points[0].x;
        sp20.y = points[0].y;
        sp20.z = points[0].z;
    }

    arg3->y = Math_Vec3f_Yaw(arg2, &sp20);
    arg3->x = Math_Vec3f_Pitch(arg2, &sp20);

    return sp20.y - arg2->y;
}
#endif

// unk_34C, a step per N64 frame, is scaled by 2/3 and rounded for 30 frames a second.
#ifdef NON_MATCHING
// func_80BCBFFC with func_80BCC448 and func_80BCAD64, which it inlines: 44 words off. MM3D holds unk_334 in r10 for
// the path index (eight registers pushed, 16 bytes of stack), copies speed to velocity.y through a core register, and
// negates sp38.x after the unk_340 store.
static void func_80BCAD64(EnScopenuts* self, s16 arg1) {
    f32 sp24 = Math_CosS(self->actor.world.rot.x) * self->actor.speed;

    switch (arg1) {
        case 1:
            self->actor.velocity.x = 0.0f;
            self->actor.velocity.z = 0.0f;
            self->actor.velocity.y = self->actor.speed;
            break;

        case 2:
            self->actor.velocity.x = Math_SinS(self->actor.world.rot.y) * self->actor.speed;
            self->actor.velocity.y = 0.0f;
            self->actor.velocity.z = Math_CosS(self->actor.world.rot.y) * self->actor.speed;
            break;

        case 3:
            self->actor.velocity.x = 0.0f;
            self->actor.velocity.y = 0.0f;
            self->actor.velocity.z = 0.0f;
            break;

        default:
            self->actor.velocity.x = Math_SinS(self->actor.world.rot.y) * sp24;
            self->actor.velocity.y = Math_SinS(self->actor.world.rot.x) * self->actor.speed;
            self->actor.velocity.z = Math_CosS(self->actor.world.rot.y) * sp24;
            break;
    }
    Actor_UpdatePos(&self->actor);
}

// MM3D's path points are not segmented, so there is no Lib_SegmentedToVirtual.
void func_80BCBFFC(EnScopenuts* self, PlayState* play) {
    Vec3s sp38;
    f32 sp34;
    s16 sp32 = 0;

    self->actor.velocity.y = 0.0f;
    self->actor.gravity = 0.0f;

    if (self->path != NULL) {
        sp34 = func_80BCC448(self->path, self->unk_334, &self->actor.world.pos, &sp38);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            sp38.y = self->actor.wallYaw;
        }

        if (self->unk_334 < 6) {
            Math_SmoothStepToS(&self->actor.world.rot.y, sp38.y, 10, 0x12C, 0);
        } else {
            Math_SmoothStepToS(&self->actor.world.rot.y, sp38.y, 10, 0x5DC, 0);
        }

        self->actor.shape.rot.y = self->actor.world.rot.y;
        self->unk_33E = 0x1000;
        self->unk_340 +=
            (s32)((self->unk_34C > 0) ? (self->unk_34C * 2.0f / 3.0f + 0.5f) : (self->unk_34C * 2.0f / 3.0f - 0.5f));
        self->actor.world.rot.x = -sp38.x;

        if (FUN_003883d4(&self->actor, self->path, self->unk_334)) {
            sp32 = 1;
        }

        if (sp34 < 10.0f) {
            if (sp32 == 1) {
                sp32 = 3;
            } else {
                sp32 = 2;
            }
        }

        if (sp32 == 3) {
            if (self->unk_334 >= (self->path->count - 1)) {
                CutsceneManager_Stop(self->csId);
                CLEAR_WEEKEVENTREG(WEEKEVENTREG_52_40);
                self->actionFunc = func_80BCC288;
            } else {
                self->unk_334++;
            }
        }
    } else if (self->actor.playerHeightRel > 500.0f) {
        CutsceneManager_Stop(self->csId);
        self->actionFunc = func_80BCC288;
    }

    Math_ApproachF(&self->actor.speed, 1.0f, 0.2f, 1.0f);
    func_80BCAD64(self, sp32);

    if (self->unk_36C == 2) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
            self->unk_36C = 3;
        } else {
            CutsceneManager_Queue(self->csId, 1);
            return;
        }
    } else if ((self->unk_36C == 1) && (self->unk_36E == 20)) {
        CutsceneManager_Stop(self->csId);
        self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
        CutsceneManager_Queue(self->csId, 1);
        self->unk_36C = 2;
    }
    self->unk_36E++;
}
#endif

#ifdef NON_MATCHING
// func_80BCB078 with func_80BCC448, which it inlines: 6 words off, two ldr where the game has one ldm for the path and
// unk_334 (0x2BA66C to 0x2BA684). MM3D's unk_340 step is 0x12F6, 2/3 of mm's 0x1C71.
void func_80BCB078(EnScopenuts* self, PlayState* play) {
    Vec3s sp30;

    if (self->path != NULL) {
        func_80BCC448(self->path, self->unk_334, &self->actor.world.pos, &sp30);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            sp30.y = self->actor.wallYaw;
        }
        Math_SmoothStepToS(&self->actor.world.rot.y, sp30.y, 10, 0x12C, 0);
        self->actor.shape.rot.y = self->actor.world.rot.y;
        self->unk_33E = 0x1000;
        self->unk_340 += 0x12F6;
        self->actor.world.rot.x = -sp30.x;
        if (FUN_003883d4(&self->actor, self->path, self->unk_334)) {
            if (self->unk_334 >= (self->path->count - 1)) {
                self->actionFunc = func_80BCB1C8;
                self->actor.speed = 0.0f;
                self->actor.gravity = -1.0f;
                return;
            }
            self->unk_334++;
        }
    }

    if (self->unk_334 >= (self->path->count - 2)) {
        Math_ApproachF(&self->actor.speed, 1.5f, 0.2f, 1.0f);
    } else {
        Math_ApproachF(&self->actor.speed, 5.0f, 0.2f, 1.0f);
    }
    Actor_MoveWithoutGravity(&self->actor);
}
#endif

static u16 func_80BCAF0C(EnScopenuts* self, PlayState* play) {
    switch (self->unk_33C) {
        case 0x0:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_BUSINESS_SCRUB_HEART_PIECE)) {
                self->unk_328 |= 1;
                Message_BombersNotebookQueueEvent(play, 0x98, 0x1638);
                Message_BombersNotebookQueueEvent(play, 0x99, 0x1638);
                return 0x1638;
            }
            return 0x162F;

        case 0x162F:
            return 0x1630;

        case 0x1630:
            return 0x1631;

        case 0x1631:
            self->unk_358 = 150;
            return 0x1632;

        case 0x1633:
            self->unk_358 = 100;
            return 0x1634;

        default:
            return 0;
    }
}

void func_80BCB6D0(EnScopenuts* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (talkState == TEXT_STATE_EVENT) {
        if (Message_ShouldAdvance(play)) {
            if (self->unk_328 & 1) {
                self->unk_328 &= ~1;
                FUN_001d17fc(MessageMgr_Get()->window, 1);
                self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
                self->unk_328 &= ~4;
                self->animIndex = 8;
                FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, self->animIndex);
                self->actionFunc = func_80BCBA00;
                return;
            } else {
                self->unk_33C = func_80BCAF0C(self, play);
                Message_StartTextbox(play, self->unk_33C, &self->actor);
            }
        }
    } else if (talkState == TEXT_STATE_CHOICE) {
        if (Message_ShouldAdvance(play)) {
            switch (Message_GetChoiceIndex()) {
                case 0:
                    if (gCommonData.save.rupees < self->unk_358) {
                        Audio_PlaySfx(NA_SE_SY_ERROR);
                        self->unk_33C = 0x1636;
                        self->unk_328 |= 1;
                        Message_StartTextbox(play, self->unk_33C, &self->actor);
                    } else {
                        Audio_PlaySfx_MessageDecide();
                        FUN_001d17fc(MessageMgr_Get()->window, 1);
                        Rupees_ChangeBy(-self->unk_358);
                        self->actionFunc = func_80BCB90C;
                    }
                    break;

                case 1:
                    Audio_PlaySfx_MessageCancel();
                    if (self->unk_358 == 150) {
                        self->unk_33C = 0x1633;
                    } else {
                        self->unk_328 |= 1;
                        self->unk_33C = 0x1635;
                    }
                    Message_StartTextbox(play, self->unk_33C, &self->actor);
                    break;

                default:
                    break;
            }
        }
    } else if (talkState == TEXT_STATE_DONE) {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
        self->actionFunc = func_80BCB980;
    }
}

#ifdef NON_MATCHING
// 15 words off, all register allocation in the distance and height tests: the game loads xzDistToPlayer into r0 and
// the bounds into r1, makes 50 in r2 and -50 in r3; armcc swaps each pair.
void func_80BCB52C(EnScopenuts* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0x7D0, 0);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_33C = func_80BCAF0C(self, play);
        Message_StartTextbox(play, self->unk_33C, &self->actor);
        self->actionFunc = func_80BCB6D0;
    } else if (((self->actor.xzDistToPlayer < 100.0f) &&
                (((self->actor.playerHeightRel < 50.0f) && (self->actor.playerHeightRel > -50.0f)) ? true : false)) ||
               self->actor.isLockedOn) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    } else if (!(((self->actor.playerHeightRel < 50.0f) && (self->actor.playerHeightRel > -50.0f)) ? true : false) ||
               !((self->actor.xzDistToPlayer < 200.0f) ? true : false)) {
        self->animIndex = 4;
        FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, 4);
        self->actionFunc = func_80BCB230;
    }
}
#endif

static s16 func_80BCABF0(Path* path) {
    Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    Vec3f sp28;
    Vec3f sp1C;

    Math_Vec3s_ToVec3f(&sp28, &points[0]);
    Math_Vec3s_ToVec3f(&sp1C, &points[1]);
    return Math_Vec3f_Yaw(&sp28, &sp1C);
}

void func_80BCBC60(EnScopenuts* self, PlayState* play) {
    f32 sp24 = self->unk_32C - self->actor.world.pos.y;
    Vec3f sp18;

    self->unk_340 +=
        (s32)((self->unk_34C > 0) ? (self->unk_34C * 2.0f / 3.0f + 0.5f) : (self->unk_34C * 2.0f / 3.0f - 0.5f));

    if (!(self->unk_370 % 6)) {
        CopyF32(&sp18.x, &self->actor.world.pos.x);
        sp18.y = self->unk_32C;
        CopyF32(&sp18.z, &self->actor.world.pos.z);
        FUN_0049a2e8(play, 20.0f, &sp18);
    }

    if (sp24 > 5.0f) {
        self->actor.velocity.y = 0.0f;
        self->actor.gravity = 0.0f;
        self->unk_372 = func_80BCABF0(self->path);
        self->actionFunc = func_80BCBD28;
    }
}
}
