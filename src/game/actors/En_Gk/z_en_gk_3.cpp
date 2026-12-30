/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gk/z_en_gk.c.
 * FUN_003593ec is mm's func_80B51970, with func_80B51398 and func_80B50954 inlined, and FUN_00359648 its func_80B51760.
 * `this` is `self`. MM3D's: the animations' ends are tested by FUN_0022dc60 at 2/3 speed (0x35957C, 0x3596A8).
 * FUN_003593ec clears flag 2 for animation 9 too (0x359460), CutsceneManager_Queue takes 1 (0x359498), and the cry is
 * 0x1000552 at the actor's position (0x3594FC). FUN_00359648 also goes from animation 9 to 11 (0x359728 to 0x359768).
 * The footsteps' frames are tested at 2/3 speed too (0x3595E0, 0x3595FC).
 * func_80B51EA4 has func_80B50E14, EnGk_HasReachedPoint and func_80B50954 inlined; the removed Lib_SegmentedToVirtual
 * calls are 0x2DED50 and 0x2DEDF0, its footsteps' frames are tested at 2/3 speed (0x2DEF80, 0x2DEF9C), and FUN_001e4d68
 * is Math_FAtan2F. Its store of wallYaw in sp38.y, never read, is mm's (z_en_gk.c:866 to 867); the game drops it. */
#include "game/actors/En_Gk/z_en_gk.h"

extern "C" {

static void func_80B50954(EnGk* self) {
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, 0x1000660);
    }
}

void FUN_003593ec(EnGk* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (((talkState == TEXT_STATE_DONE) || (talkState == TEXT_STATE_EVENT)) && Message_ShouldAdvance(play)) {
        if ((self->unk_31C == 0xE84) || (self->unk_31C == 0xE99)) {
            CutsceneManager_Stop(self->csId);
            self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
            CutsceneManager_Queue(self->csId, 1);
            self->actionFunc = FUN_00266610;
            return;
        }

        if (self->unk_4E4 & 1) {
            self->unk_4E4 &= ~1;
            self->unk_4E4 &= ~4;
            if ((self->animIndex == ENGK_ANIM_10) || (self->animIndex == ENGK_ANIM_9)) {
                self->unk_4E4 &= ~2;
            }
            self->actionFunc = FUN_00359648;
            return;
        }

        self->unk_31C = FUN_003b93f4(self, play);
        Message_StartTextbox(play, self->unk_31C, &self->actor);
        if (self->unk_31C == 0xE80) {
            self->unk_4E4 |= 2;
        } else if (self->unk_31C == 0xE89) {
            self->actionFunc = FUN_0039a838;
        }
    }

    if (self->unk_4E4 & 2) {
        FUN_00486f04(&self->actor.world.pos, 0x1000552);
        if (self->animIndex != ENGK_ANIM_10) {
            if (self->animIndex != ENGK_ANIM_9) {
                self->animIndex = ENGK_ANIM_9;
                FUN_00503698(&self->skelAnime, D_0067746C, ENGK_ANIM_9);
            } else {
                func_80B51398(self, play);
            }
        }
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (self->animIndex == ENGK_ANIM_6) {
        func_80B50954(self);
    }
}

void FUN_00359648(EnGk* self, PlayState* play) {
    s16 endFrame;

    if (self->animIndex == ENGK_ANIM_11) {
        endFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067746C[self->animIndex].animation);
        if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
            self->animIndex = ENGK_ANIM_5;
            FUN_00503698(&self->skelAnime, D_0067746C, self->animIndex);
        }
    } else if (self->animIndex == ENGK_ANIM_10) {
        endFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067746C[self->animIndex].animation);
        if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
            self->animIndex = ENGK_ANIM_11;
            FUN_00503698(&self->skelAnime, D_0067746C, self->animIndex);
        }
    } else {
        if (self->animIndex == ENGK_ANIM_9) {
            endFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067746C[self->animIndex].animation);
            if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3.0f)) {
                self->animIndex = ENGK_ANIM_11;
                FUN_00503698(&self->skelAnime, D_0067746C, self->animIndex);
            }
        }

        if (Flags_GetSwitch(play, ENGK_GET_SWITCH_FLAG(&self->actor))) {
            SET_WEEKEVENTREG(WEEKEVENTREG_40_40);
            self->actionFunc = FUN_00266610;
            return;
        }

        if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
            self->unk_4E4 |= 4;
            self->unk_31C = FUN_003b93f4(self, play);
            Message_StartTextbox(play, self->unk_31C, &self->actor);
            self->actionFunc = FUN_003593ec;
            if (self->unk_31C == 0xE81) {
                self->animIndex = ENGK_ANIM_0;
                self->unk_4E4 |= 2;
            }
        } else if (((self->actor.xzDistToPlayer < 100.0f) || self->actor.isLockedOn) &&
                   (gCommonData.entrance != 0xD010)) {
            Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
        }

        if (self->unk_4E4 & 4) {
            Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
            self->actor.world.rot.y = self->actor.shape.rot.y;
        }
    }
}

static s32 EnGk_HasReachedPoint(EnGk* self, Path* path, s32 pointIndex) {
    Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    s32 count = path->count;
    s32 index = pointIndex;
    s32 reached = false;
    f32 diffX;
    f32 diffZ;
    f32 px;
    f32 pz;
    f32 d;
    Vec3f point;

    Math_Vec3s_ToVec3f(&point, &points[index]);

    if (index == 0) {
        diffX = points[1].x - points[0].x;
        diffZ = points[1].z - points[0].z;
    } else if (index == (count - 1)) {
        diffX = points[count - 1].x - points[count - 2].x;
        diffZ = points[count - 1].z - points[count - 2].z;
    } else {
        diffX = points[index + 1].x - points[index - 1].x;
        diffZ = points[index + 1].z - points[index - 1].z;
    }

    Math3D_RotateXZPlane(&point, RAD_TO_BINANG(FUN_001e4d68(diffX, diffZ)), &px, &pz, &d);

    if (((px * self->actor.world.pos.x) + (pz * self->actor.world.pos.z) + d) > 0.0f) {
        reached = true;
    }

    return reached;
}

static f32 func_80B50E14(Path* path, s32 arg1, Vec3f* arg2, Vec3s* arg3) {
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

void func_80B51EA4(EnGk* self, PlayState* play) {
    Vec3s sp38;
    s16 sp36;

    if (self->path != NULL) {
        func_80B50E14(self->path, self->unk_1EC, &self->actor.world.pos, &sp38);
        Math_SmoothStepToS(&self->actor.world.rot.y, sp38.y, 5, 0x1000, 0x100);
        self->actor.shape.rot.y = self->actor.world.rot.y;
        sp36 = self->actor.shape.rot.y - sp38.y;
        if (EnGk_HasReachedPoint(self, self->path, self->unk_1EC)) {
            if (self->unk_1EC >= (self->path->count - 1)) {
                CutsceneManager_Stop(self->csId);
                Actor_Kill(&self->actor);
            } else {
                self->unk_1EC++;
            }
        }

        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            sp38.y = self->actor.wallYaw;
        }

        if (ABS_ALT(sp36) < 0x2AAA) {
            Math_ApproachF(&self->actor.speed, 3.0f, 0.2f, 0.5f);
        }
        Actor_MoveWithGravity(&self->actor);
    }
    func_80B50954(self);
}
}
