/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Um/z_obj_um.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: an empty path returns
 * sp3C (0 there, as mm's 0), the last-point test is pointIndex == count - 1 (mm's pointIndex + 1 == count), and the
 * donkey is read as the Actor it is. ObjUm_RotatePlayerView is static (MM3D inlines it). The Lib_SegmentedToVirtual
 * call is the one word armlink turns into a nop.
 * Also MM3D's: ObjUm_RanchWaitPathFinished (inlined in func_80B7A070) adds 667 to wheelRot (mm's 1000, 2/3 at
 * 30 fps) and sets gCommonData's nextTransitionType to TRANS_TYPE_64 (mm's TRANS_TYPE_FADE_WHITE) and play->unk_C535
 * to 0; func_80B7ABE4 likewise adds 667; func_80B7AB78 and func_80B7ABE4 compare lastTime with CURRENT_TIME (mm
 * compares CURRENT_TIME with lastTime); ObjUm_StartCs also sets OBJ_UM_FLAG_4000 (MM3D only); CutsceneManager_IsNext
 * and CutsceneManager_Queue take MM3D's second argument; mm's play->msgCtx.currentTextId is
 * Message_GetCurrentTextId() (include/z3Dmessage.h). ObjUm_ChangeAnim plays MM3D's animation indices, morphs over 6
 * frames (mm's 3) from the look-back animation to the idle one, and drops mm's fake sUmAnims[0] test; sUmAnims is
 * placed at its address (symbols/data.csv). ObjUm_SetupAction, ObjUm_RotatePlayer, func_80B79524 and
 * ObjUm_RanchWaitPathFinished are static (MM3D inlines them). func_80B7A070, func_80B7ABE4 and ObjUm_ChangeAnim are
 * context (NON_MATCHING); ObjUm_ChangeAnim is 6 words off: the game reaches sUmAnims[3 - animIndex] in the look-back
 * branch from a second literal, &sUmAnims[3], where armcc folds it into sUmAnims (its two play-speed stores are
 * FUN_004f7144, which the linker inlines).
 * ObjUm_PostMilkRunWaitPathFinished adds 667 to wheelRot (mm's 1000), calls FUN_001b2574(false), sets play->unk_C535 to
 * 0, uses TRANS_TYPE_64 for both transitions (mm's second is TRANS_TYPE_FADE_WHITE), and copies the new time to
 * unk_036A2.
 * func_80B78EBC (static, inlined in func_80B7A7AC) sets both yaws first (0x2F296C) and also the player's `lookBase`
 * (0x2F299C).
 * ObjUm_RunMinigame adds 1333 to wheelRot (0x3DE3A4; mm's 2000), hands play->unk_CCC4 to FUN_0020b9ec (0x3DE3E8), and
 * ends the run in path state 4 (0x3DE3EC; mm's 1) or OBJUM_PATH_STATE_FINISH; mm's switch is written as an if, as the
 * game compares 4 first. The flag 31_80 is cleared before seqId is set (0x3DE41C), the last two flag checks are nested
 * (0x3DE434; as one condition armcc tests both bits at once), and both exits set play->unk_C535 to 0. Each uses one
 * type for both transitions, TRANS_TYPE_64 in the first (0x3DE490) and TRANS_TYPE_FADE_BLACK in the second (0x3DE460),
 * where mm uses TRANS_TYPE_64 and then TRANS_TYPE_FADE_WHITE in both. FUN_00247430 is where mm has func_80B78DF0, and
 * FUN_00549dac, which func_80B7A7AC sets, where it has func_80B7A614. FUN_00549dac uses CopyVec3f. */
#include "game/actors/Obj_Um/z_obj_um.h"
#include "game/actors/En_Horse/z_en_horse.h"
#include "copy_vec3f.h"

extern "C" {

static void ObjUm_RotatePlayerView(ObjUm* self, PlayState* play, s16 angle) {
    Player* player = GET_PLAYER(play);

    player->actor.focus.rot.y += angle;
}

ObjUmPathState ObjUm_UpdatePath(ObjUm* self, PlayState* play) {
    Path* path = &play->setupPathList[self->pathIndex];
    s32 pathCount;
    Vec3s* pathPoints;
    f32 xDiff;
    f32 zDiff;
    Vec3f sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    s32 angle;
    ObjUmPathState sp3C;
    s16 yawDiff;

    pathCount = path->count;
    pathPoints = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    sp3C = OBJUM_PATH_STATE_0;

    if (pathCount == 0) {
        return sp3C;
    }

    Math_Vec3s_ToVec3f(&sp50, &pathPoints[self->pointIndex]);

    if (self->pointIndex == 0) {
        xDiff = pathPoints[1].x - pathPoints[0].x;
        zDiff = pathPoints[1].z - pathPoints[0].z;
    } else if (self->pointIndex == (path->count - 1)) {
        xDiff = pathPoints[path->count - 1].x - pathPoints[path->count - 2].x;
        zDiff = pathPoints[path->count - 1].z - pathPoints[path->count - 2].z;
    } else {
        xDiff = pathPoints[self->pointIndex + 1].x - pathPoints[self->pointIndex - 1].x;
        zDiff = pathPoints[self->pointIndex + 1].z - pathPoints[self->pointIndex - 1].z;
    }

    angle = Math_Atan2S(xDiff, zDiff);

    Math3D_RotateXZPlane(&sp50, angle, &sp4C, &sp48, &sp44);
    if (((self->dyna.actor.world.pos.x * sp4C) + (sp48 * self->dyna.actor.world.pos.z) + sp44) > 0.0f) {
        self->pointIndex++;

        if (self->pointIndex >= (pathCount - 7)) {
            sp3C = OBJUM_PATH_STATE_3;
        }
        if (self->pointIndex >= (pathCount - 3)) {
            sp3C = OBJUM_PATH_STATE_1;
        }
        if (self->pointIndex >= (pathCount - 2)) {
            sp3C = OBJUM_PATH_STATE_4;
        }
        if (self->pointIndex >= pathCount) {
            self->pointIndex = 0;
            sp3C = OBJUM_PATH_STATE_FINISH;
        }

        Math_Vec3s_ToVec3f(&sp50, &pathPoints[self->pointIndex]);
    }

    if (self->donkey != NULL) {
        self->dyna.actor.world.rot.y = Math_Vec3f_Yaw(&self->dyna.actor.world.pos, &sp50);
        Horse_RotateToPoint(self->donkey, &sp50, 0x190);

        yawDiff = self->donkey->shape.rot.y - self->dyna.actor.shape.rot.y;
        if (fabsf(yawDiff) < 2730.0f) {
            if (fabsf(yawDiff) < 100.0f) {
                self->dyna.actor.shape.rot.y = self->donkey->shape.rot.y;
            } else if (yawDiff > 0) {
                self->dyna.actor.shape.rot.y += 0x64;
                yawDiff = 0x64;
            } else if (yawDiff < 0) {
                self->dyna.actor.shape.rot.y -= 0x64;
                yawDiff = -0x64;
            }
        } else if (yawDiff > 0) {
            self->dyna.actor.shape.rot.y += 0x190;
            yawDiff = 0x190;
        } else if (yawDiff < 0) {
            self->dyna.actor.shape.rot.y -= 0x190;
            yawDiff = -0x190;
        }

        if (self->flags & (OBJ_UM_FLAG_0010 | OBJ_UM_FLAG_0004)) {
            ObjUm_RotatePlayerView(self, play, yawDiff);
        }
    }

    if (self->animIndex == OBJ_UM_ANIM_TROT) {
        self->dyna.actor.speed = 4.0f;
    } else if (self->animIndex == OBJ_UM_ANIM_GALLOP) {
        self->dyna.actor.speed = 8.0f;
    }

    return sp3C;
}

static void ObjUm_SetupAction(ObjUm* self, ObjUmActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

static void ObjUm_RotatePlayer(ObjUm* self, PlayState* play, s16 angle) {
    Player* player = GET_PLAYER(play);

    player->actor.shape.rot.y = player->actor.world.rot.y = player->yaw = self->dyna.actor.shape.rot.y + angle;
}

static void func_80B78EBC(ObjUm* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->yaw = player->actor.focus.rot.y = player->actor.shape.rot.y;
    player->actor.focus.rot.x = 0;
    player->actor.focus.rot.z = 0;

    player->headLimbRot.x = 0;
    player->headLimbRot.y = 0;
    player->headLimbRot.z = 0;

    player->upperLimbRot.x = 0;
    player->upperLimbRot.y = 0;
    player->upperLimbRot.z = 0;

    player->lookBase.y = player->actor.focus.rot.y;
    player->lookBase.x = 0;
    player->lookBase.z = 0;
}

static void func_80B79524(ObjUm* self) {
    Actor_Kill(&self->dyna.actor);
    if (self->donkey != NULL) {
        Actor_Kill(self->donkey);
    }
}

static void ObjUm_RanchWaitPathFinished(ObjUm* self, PlayState* play) {
    self->wheelRot += 667;
    self->flags &= ~OBJ_UM_FLAG_WAITING;
    ObjUm_ChangeAnim(self, play, OBJ_UM_ANIM_TROT);

    switch (ObjUm_UpdatePath(self, play)) {
        case OBJUM_PATH_STATE_1:
        case OBJUM_PATH_STATE_FINISH:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_31_80)) {
                CutsceneManager_Stop(self->dyna.actor.csId);
                play->nextEntrance = ENTRANCE(MILK_ROAD, 5);
                play->transitionType = TRANS_TYPE_64;
                play->unk_C535 = 0;
                gCommonData.nextTransitionType = TRANS_TYPE_64;
                play->transitionTrigger = TRANS_TRIGGER_START;
            } else {
                func_80B79524(self);
            }
            break;

        default:
            Actor_MoveWithGravity(&self->dyna.actor);
            break;
    }
}

// mm's ObjUm_PreMilkRunDialogueHandler. MM3D's also turns the player with the cart and resets where the player looks
// (0x373A68 to 0x373AC4), and clears the look-back flag after its stores (0x373AF8 to 0x373B08).
static void ObjUm_PreMilkRunDialogueHandler(ObjUm* self, PlayState* play) {
    ObjUm_SetPlayerPosition(self, play);
    ObjUm_RotatePlayer(self, play, 0);
    func_80B78EBC(self, play);
    self->flags |= OBJ_UM_FLAG_0004;

    switch (Message_GetCurrentTextId()) {
        case 0x33B8:
            self->unk_4CC = 0;
            self->mouthTexIndex = 3;
            break;

        case 0x33B9:
            self->unk_4CC = 2;
            self->mouthTexIndex = 0;
            break;

        default:
            self->unk_4CC = 0;
            self->mouthTexIndex = 0;
            self->flags &= ~OBJ_UM_FLAG_LOOK_BACK;
            break;
    }
}

// FUN_00373a18 (0x373A18): mm's func_80B7A240. It compares lastTime with CURRENT_TIME in that order (0x373A34).
void FUN_00373a18(ObjUm* self, PlayState* play) {
    ObjUm_ChangeAnim(self, play, OBJ_UM_ANIM_IDLE);
    if (self->lastTime != CURRENT_TIME) {
        ObjUm_SetupAction(self, FUN_00248704);
    }

    self->lastTime = CURRENT_TIME;
    ObjUm_PreMilkRunDialogueHandler(self, play);
}

void ObjUm_RanchStartCs(ObjUm* self, PlayState* play) {
    ObjUm_ChangeAnim(self, play, OBJ_UM_ANIM_IDLE);

    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        self->lastTime = CURRENT_TIME;
        ObjUm_SetupAction(self, func_80B7A0E0);
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}

#ifdef NON_MATCHING
// 12 words off: the player and its yaw, and the text id, are in the other registers.
void func_80B7A070(ObjUm* self, PlayState* play) {
    ObjUm_RanchWaitPathFinished(self, play);
    ObjUm_RotatePlayer(self, play, 0);

    switch (Message_GetCurrentTextId()) {
        case 0x33B6:
            self->unk_4CC = 1;
            self->mouthTexIndex = 1;
            break;

        default:
            self->unk_4CC = 0;
            self->mouthTexIndex = 0;
            break;
    }
}
#endif

void ObjUm_RunMinigame(ObjUm* self, PlayState* play) {
    ObjUmPathState pathState;

    ObjUm_SetPlayerPosition(self, play);
    ObjUm_RotatePlayer(self, play, 0x7FFF);
    self->wheelRot += 1333;
    self->flags |= OBJ_UM_FLAG_0010;
    ObjUm_ChangeAnim(self, play, OBJ_UM_ANIM_GALLOP);

    pathState = ObjUm_UpdatePath(self, play);
    FUN_0020b9ec(play->unk_CCC4, 0);

    if ((pathState == OBJUM_PATH_STATE_4) || (pathState == OBJUM_PATH_STATE_FINISH)) {
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_31_80);
        gCommonData.seqId = (u8)NA_BGM_DISABLED;
        gCommonData.ambienceId = AMBIENCE_ID_DISABLED;

        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_ESCORTED_CREMIA)) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_52_02)) {
                if (!self->areAllPotsBroken) {
                    play->nextEntrance = ENTRANCE(MILK_ROAD, 6);
                    play->transitionType = TRANS_TYPE_64;
                    play->unk_C535 = 0;
                    gCommonData.nextTransitionType = TRANS_TYPE_64;
                    play->transitionTrigger = TRANS_TRIGGER_START;
                    SET_WEEKEVENTREG(WEEKEVENTREG_ESCORTED_CREMIA);
                    CLEAR_WEEKEVENTREG(WEEKEVENTREG_52_02);
                } else {
                    play->nextEntrance = ENTRANCE(ROMANI_RANCH, 8);
                    play->transitionType = TRANS_TYPE_FADE_BLACK;
                    play->unk_C535 = 0;
                    gCommonData.nextTransitionType = TRANS_TYPE_FADE_BLACK;
                    play->transitionTrigger = TRANS_TRIGGER_START;
                    SET_WEEKEVENTREG(WEEKEVENTREG_52_02);
                    CLEAR_WEEKEVENTREG(WEEKEVENTREG_ESCORTED_CREMIA);
                }
            }
        }
    } else {
        Actor_MoveWithGravity(&self->dyna.actor);
        FUN_00247430(self, play);
    }
}

#ifdef NON_MATCHING
// mm's func_80B7A614, about 57 words off.
// MM3D's: the cutscene waits for unk_4DC >= 1 (0x549E44; mm's > 0). As it starts, the cart is put on the path's point
// 35, facing 36, and the two bandits on unk_360[0] and [1] (0x549EE0 to 0x54A004), and the function returns without
// Actor_MoveWithGravity (0x54A014). There the game keeps the bandits, their parts from 0x1000 and the constant 1 in
// other registers.
void FUN_00549dac(ObjUm* self, PlayState* play) {
    ObjUm_SetPlayerPosition(self, play);
    ObjUm_RotatePlayer(self, play, 0x7FFF);
    self->wheelRot += 1333;
    self->flags |= OBJ_UM_FLAG_0010;
    self->flags |= OBJ_UM_FLAG_PLAYING_MINIGAME;
    ObjUm_ChangeAnim(self, play, OBJ_UM_ANIM_GALLOP);

    if ((ObjUm_UpdatePath(self, play) == OBJUM_PATH_STATE_3) && (self->unk_4DC == 0)) {
        self->unk_4DC = 1;
    } else if (self->unk_4DC >= 1) {
        if (self->unk_4DC == 1) {
            s32 i;

            self->areAllPotsBroken = true;

            for (i = 0; i < ARRAY_COUNT(self->potsLife); i++) {
                if (self->potsLife[i] != 1) {
                    self->areAllPotsBroken = false;
                    break;
                }
            }

            self->flags |= OBJ_UM_FLAG_MINIGAME_FINISHED;
        }

        self->unk_4DC++;
    }

    if (self->flags & OBJ_UM_FLAG_MINIGAME_FINISHED) {
        s32 csId = CutsceneManager_GetAdditionalCsId(self->dyna.actor.csId);

        if (self->areAllPotsBroken) {
            csId = CutsceneManager_GetAdditionalCsId(csId);
        }
        if (CutsceneManager_IsNext(csId, 0)) {
            EnHorse* bandit1;
            EnHorse* bandit2;

            CutsceneManager_StartWithPlayerCs(csId, &self->dyna.actor);
            ObjUm_SetupAction(self, ObjUm_RunMinigame);
            self->flags &= ~OBJ_UM_FLAG_PLAYING_MINIGAME;

            self->pointIndex = 36;
            {
                Path* path = &play->setupPathList[self->pathIndex];
                Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
                Vec3f nextPos;

                Math_Vec3s_ToVec3f(&self->dyna.actor.world.pos, &points[self->pointIndex - 1]);
                Math_Vec3s_ToVec3f(&nextPos, &points[self->pointIndex]);
                self->dyna.actor.world.rot.y = Math_Vec3f_Yaw(&self->dyna.actor.world.pos, &nextPos);
            }

            bandit1 = self->bandit1;
            bandit2 = self->bandit2;
            CopyVec3f(&bandit1->banditPosition, &self->unk_360[0]);
            CopyVec3f(&bandit2->banditPosition, &self->unk_360[1]);
            bandit1->unk_588 = bandit2->unk_588 = self->dyna.actor.shape.rot.y;
            bandit1->unk_55C = bandit2->unk_55C = 0;
            bandit1->unk_550 = 0;
            bandit2->unk_550 = 1;
            FUN_00469694(self, bandit1, bandit2, play);
            FUN_00469694(self, bandit2, bandit1, play);
            bandit1->unk_55C += 10;
            bandit1->unk_560 += 10;
            bandit2->unk_55C += 10;
            bandit2->unk_560 += 10;
            FUN_00247430(self, play);
            return;
        }
        CutsceneManager_Queue(csId, 1);
    }

    Actor_MoveWithGravity(&self->dyna.actor);
    FUN_00247430(self, play);
}
#endif

void func_80B7A7AC(ObjUm* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->unk_4DC = 0;
    self->areAllPotsBroken = false;
    player->stateFlags1 &= ~PLAYER_STATE1_20;
    ObjUm_SetPlayerPosition(self, play);
    ObjUm_RotatePlayer(self, play, 0x7FFF);
    func_80B78EBC(self, play);
    self->flags |= OBJ_UM_FLAG_0010;
    FUN_00247430(self, play);
    self->flags |= OBJ_UM_FLAG_0004;
    ObjUm_ChangeAnim(self, play, OBJ_UM_ANIM_GALLOP);
    ObjUm_SetupAction(self, FUN_00549dac);
}

void ObjUm_StartCs(ObjUm* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->stateFlags1 |= PLAYER_STATE1_20;
    ObjUm_SetPlayerPosition(self, play);
    ObjUm_RotatePlayer(self, play, 0);
    self->flags |= OBJ_UM_FLAG_4000 | OBJ_UM_FLAG_0004;

    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        self->lastTime = CURRENT_TIME;
        ObjUm_SetupAction(self, func_80B7ABE4);
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}

void func_80B7AB78(ObjUm* self, PlayState* play) {
    ObjUm_ChangeAnim(self, play, OBJ_UM_ANIM_IDLE);
    if (self->lastTime != CURRENT_TIME) {
        ObjUm_SetupAction(self, func_80B7ABE4);
    }

    self->lastTime = CURRENT_TIME;
    func_80B7A860(self, play);
}

#ifdef NON_MATCHING
// 9 words off: the save context's and lastTime's base registers are swapped.
void func_80B7ABE4(ObjUm* self, PlayState* play) {
    self->wheelRot += 667;

    ObjUm_ChangeAnim(self, play, OBJ_UM_ANIM_TROT);
    switch (ObjUm_UpdatePath(self, play)) {
        case OBJUM_PATH_STATE_FINISH:
            func_80B79524(self);
            break;

        default:
            if (self->lastTime == CURRENT_TIME) {
                ObjUm_SetupAction(self, func_80B7AB78);
            }

            self->lastTime = CURRENT_TIME;
            Actor_MoveWithGravity(&self->dyna.actor);
            func_80B7A860(self, play);
            break;
    }
}
#endif

void ObjUm_PostMilkRunStartCs(ObjUm* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->stateFlags1 |= PLAYER_STATE1_20;
    ObjUm_SetPlayerPosition(self, play);
    ObjUm_RotatePlayer(self, play, 0);
    self->flags |= OBJ_UM_FLAG_0004;
    ObjUm_ChangeAnim(self, play, OBJ_UM_ANIM_IDLE);

    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        ObjUm_SetupAction(self, ObjUm_PostMilkRunWaitPathFinished);
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}

#ifdef NON_MATCHING
typedef struct struct_80B7C25C {
    /* 0x0 */ s32 anim;
    /* 0x4 */ s32 doesMove; // `true` if the animation is intended to be used while the actor is moving
} struct_80B7C25C;          // size = 0x8

static struct_80B7C25C sUmAnims[] = {
    { gUmTrotAnim, true },      // OBJ_UM_ANIM_TROT
    { gUmGallopAnim, true },    // OBJ_UM_ANIM_GALLOP
    { gUmIdleAnim, false },     // OBJ_UM_ANIM_IDLE
    { -1, false },              // OBJ_UM_ANIM_3, mm's NULL
    { gUmLookBackAnim, false }, // OBJ_UM_ANIM_LOOK_BACK
};

void ObjUm_ChangeAnim(ObjUm* self, PlayState* play, s32 animIndex) {
    s32 changeAnim;
    s32 temp;
    s32 indexTemp = animIndex;
    f32 animPlaybackSpeed = 0.0f;

    if (sUmAnims[animIndex].doesMove) {
        self->flags |= OBJ_UM_FLAG_MOVING;
    } else {
        self->flags &= ~OBJ_UM_FLAG_MOVING;
    }

    if (animIndex == OBJ_UM_ANIM_TROT) {
        animPlaybackSpeed = self->dyna.actor.speed * 0.25f;
    } else if (animIndex == OBJ_UM_ANIM_GALLOP) {
        animPlaybackSpeed = self->dyna.actor.speed * 0.2f;
    } else if (animIndex == OBJ_UM_ANIM_IDLE) {
        animPlaybackSpeed = 1.0f;
    }
    FUN_004f7144(&self->skelAnime, animPlaybackSpeed);

    if (self->flags & OBJ_UM_FLAG_LOOK_BACK) {
        FUN_004f7144(&self->skelAnime, 1.0f);
        animIndex = OBJ_UM_ANIM_MINUS_1;
    }

    changeAnim = (self->animIndex != animIndex);
    if (SkelAnime_Update(&self->skelAnime) || changeAnim) {
        self->animIndex = animIndex;

        if (animIndex != OBJ_UM_ANIM_MINUS_1) {
            if (self->donkey != NULL) {
                ((EnHorse*)self->donkey)->unk_538 = animIndex;
            }

            if (changeAnim) {
                if ((self->skelAnime.unk_3C.animation == gUmLookBackAnim) &&
                    (sUmAnims[animIndex].anim == gUmIdleAnim)) {
                    FUN_00515538(&self->skelAnime, sUmAnims[animIndex].anim, -6.0f);
                } else {
                    FUN_00515538(&self->skelAnime, sUmAnims[animIndex].anim, -3.0f);
                }
            } else {
                FUN_0050f550(&self->skelAnime, sUmAnims[animIndex].anim);
            }
        } else {
            EnHorse* donkey = (EnHorse*)self->donkey;

            if (donkey != NULL) {
                donkey->unk_538 = indexTemp;
            }

            if (changeAnim) {
                temp = 3 - animIndex; // OBJ_UM_ANIM_LOOK_BACK
                FUN_00515538(&self->skelAnime, sUmAnims[temp].anim, -10.0f);
            } else {
                temp = 3 - animIndex; // OBJ_UM_ANIM_LOOK_BACK
                FUN_0050f550(&self->skelAnime, sUmAnims[temp].anim);
            }
        }
    }

    if ((self->wheelRot / 0x199A) != self->unk_420) {
        self->unk_420 = self->wheelRot / 0x199A;
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_CART_WHEEL);
    }
}
#endif

void ObjUm_PostMilkRunWaitPathFinished(ObjUm* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->stateFlags1 |= PLAYER_STATE1_20;
    ObjUm_SetPlayerPosition(self, play);
    ObjUm_RotatePlayer(self, play, 0);
    self->flags |= OBJ_UM_FLAG_0004;
    self->wheelRot += 667;
    ObjUm_ChangeAnim(self, play, OBJ_UM_ANIM_TROT);

    if ((ObjUm_UpdatePath(self, play) == OBJUM_PATH_STATE_4) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_59_02)) {
        CutsceneManager_Stop(self->dyna.actor.csId);
        FUN_001b2574(false);
        SET_WEEKEVENTREG(WEEKEVENTREG_59_02);
        gCommonData.nextCutsceneIndex = 0xFFF3;
        play->nextEntrance = ENTRANCE(TERMINA_FIELD, 0);
        play->transitionType = TRANS_TYPE_64;
        play->unk_C535 = 0;
        gCommonData.nextTransitionType = TRANS_TYPE_64;
        play->transitionTrigger = TRANS_TRIGGER_START;
        gCommonData.save.time += CLOCK_TIME(1, 0) + 2;
        gCommonData.unk_036A2 = gCommonData.save.time;
    }
    Actor_MoveWithGravity(&self->dyna.actor);
}
}
