/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gg2/z_en_gg2.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - func_80B3AE60 tests the animation's end with FUN_0022dc60(skel, endFrame, 2.0f / 3), MM3D's Animation_OnFrame,
 *   where mm compares curFrame with endFrame (an s16 there, an f32 here); the last frame comes from FUN_00240c08,
 *   which takes the skeleton, the animations are indices, and the changes go through Actor_ChangeAnimationByInfo2;
 * - CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0 and 1).
 * - func_80B3AFB0 offers to talk when the player, within 100.0f, faces the Goron (yawDiff < 0x4000), where mm needs
 *   the player between 50.0f and 100.0f, and offers with Actor_OfferTalk(100.0f) where mm calls
 *   Actor_OfferTalkNearColChkInfoCylinder.
 * func_80B3B7E4 is static because MM3D inlines it. FUN_003cea40 is mm's func_80B3B5D4. */
#include "game/actors/En_Gg2/z_en_gg2.h"

extern "C" {

static f32 func_80B3B7E4(Path* path, s32 arg1, Vec3f* arg2, Vec3s* arg3) {
    Vec3s* points;
    Vec3f sp20;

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

void func_80B3AE60(EnGg2* self, PlayState* play) {
    f32 endFrame = FUN_00240c08(&self->skelAnime, sEnGg2AnimationInfo[self->animIndex].animation);

    if (FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
        switch (self->animIndex) {
            case ENGG2_ANIM_0:
                self->animIndex = ENGG2_ANIM_1;
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGg2AnimationInfo, ENGG2_ANIM_1);
                self->actionFunc = func_80B3B0A0;
                break;

            case ENGG2_ANIM_1:
            case ENGG2_ANIM_8:
                self->animIndex = ENGG2_ANIM_5;
                self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGg2AnimationInfo, ENGG2_ANIM_5);
                self->actionFunc = func_80B3B120;
                break;

            case ENGG2_ANIM_5:
                self->animIndex = ENGG2_ANIM_6;
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGg2AnimationInfo, ENGG2_ANIM_0);
                self->actionFunc = func_80B3B21C;
                break;

            case ENGG2_ANIM_6:
                self->animIndex = ENGG2_ANIM_7;
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGg2AnimationInfo, ENGG2_ANIM_5);
                self->actionFunc = func_80B3B294;
                break;

            default:
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGg2AnimationInfo, ENGG2_ANIM_0);
                self->actionFunc = func_80B3AFB0;
                break;
        }
    }
}

void func_80B3AFB0(EnGg2* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_2F0 = 1;
        self->actionFunc = func_80B3AE60;
    } else {
        Player* player = GET_PLAYER(play);
        s16 yawDiff = ABS_ALT((s16)(self->actor.yawTowardsPlayer - player->actor.shape.rot.y - 0x8000));

        if ((self->actor.xzDistToPlayer < 100.0f) && (yawDiff < 0x4000) &&
            CHECK_FLAG_ALL(self->actor.flags, ACTOR_FLAG_REACT_TO_LENS)) {
            Actor_OfferTalk(&self->actor, play, 100.0f);
            self->actor.textId = 0xCE4;
        }
    }
}

void func_80B3B120(EnGg2* self, PlayState* play) {
    Vec3s sp30;

    if (self->path != NULL) {
        func_80B3B7E4(self->path, self->unk_1DC, &self->actor.world.pos, &sp30);
        Math_SmoothStepToS(&self->actor.world.rot.y, sp30.y, 4, 0x3E8, 1);
        self->actor.shape.rot.y = self->actor.world.rot.y;
        Math_SmoothStepToS(&self->actor.shape.rot.x, sp30.x, 4, 0x3E8, 1);
        self->actor.world.rot.x = -self->actor.shape.rot.x;
        if (EnGg2_HasReachedPoint(self, self->path, self->unk_1DC)) {
            if (self->unk_1DC >= (self->path->count - 2)) {
                self->actionFunc = func_80B3AE60;
                self->actor.speed = 0.0f;
            } else {
                self->unk_1DC++;
            }
        }
        Math_ApproachF(&self->actor.speed, 5.0f, 0.2f, 1.0f);
    }
}

void FUN_003cea40(EnGg2* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
        self->actionFunc = func_80B3AE60;
    } else {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        CutsceneManager_Queue(self->csId, 1);
    }
}
}
