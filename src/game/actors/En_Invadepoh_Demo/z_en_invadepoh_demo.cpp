/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Invadepoh_Demo/z_en_invadepoh_demo.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's cutscene frames are the N64 game's times 1.5, rounded up.
 * FUN_0033060c and FUN_00529e58 are mm's EnInvadepohDemo_Alien_FollowPath and EnInvadepohDemo_Romani_FollowPath,
 * which have the same code.
 * EnInvadepohDemo_Alien_Init kills the actor when objectSlot < 0 (mm's objectSlot <= OBJECT_SLOT_NONE).
 */
#include "game/actors/En_Invadepoh_Demo/z_en_invadepoh_demo.h"

extern "C" {

void EnInvadepohDemo_Cow_FollowPath(EnInvadepohDemo* self, PlayState* play) {
    Path* path = &play->setupPathList[self->pathIndex];
    s32 pathCount = path->count;
    Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    Vec3f point;

    if (pathCount != 0) {
        if (((self->cueId == EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_1) && (play->csCtx.curFrame == 515)) ||
            ((self->cueId == EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_2) && (play->csCtx.curFrame == 632)) ||
            ((self->cueId == EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_3) && (play->csCtx.curFrame == 782))) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_COW_CRY);
        }

        Math_Vec3s_ToVec3f(&point, &points[self->pointIndex]);
        if (Math_Vec3f_StepTo(&self->actor.world.pos, &point, self->speed) < self->speed) {
            self->pointIndex++;
            if (self->pointIndex >= pathCount) {
                Actor_Kill(&self->actor);
            }
        } else {
            EnInvadepohDemo_Cow_UpdateCommon(self, play);
        }
    }
}

void FUN_0033060c(EnInvadepohDemo* self, PlayState* play) {
    Path* path = &play->setupPathList[self->pathIndex];
    s32 pathCount = path->count;
    Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    Vec3f point;

    if (pathCount != 0) {
        Math_Vec3s_ToVec3f(&point, &points[self->pointIndex]);
        if (Math_Vec3f_StepTo(&self->actor.world.pos, &point, self->speed) < self->speed) {
            self->pointIndex++;
            if (self->pointIndex >= pathCount) {
                Actor_Kill(&self->actor);
            }
        } else {
            FUN_004cfab0(&self->skelAnime);
        }
    }
}

void FUN_00529e58(EnInvadepohDemo* self, PlayState* play) {
    Path* path = &play->setupPathList[self->pathIndex];
    s32 pathCount = path->count;
    Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    Vec3f point;

    if (pathCount != 0) {
        Math_Vec3s_ToVec3f(&point, &points[self->pointIndex]);
        if (Math_Vec3f_StepTo(&self->actor.world.pos, &point, self->speed) < self->speed) {
            self->pointIndex++;
            if (self->pointIndex >= pathCount) {
                Actor_Kill(&self->actor);
            }
        } else {
            FUN_004cfab0(&self->skelAnime);
        }
    }
}

void EnInvadepohDemo_Ufo_FollowPath(EnInvadepohDemo* self, PlayState* play) {
    Path* path = &play->setupPathList[self->pathIndex];
    s32 pathCount = path->count;
    Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    Vec3f point;

    if (pathCount != 0) {
        self->ufoRotZ += 0x258;
        Math_Vec3s_ToVec3f(&point, &points[self->pointIndex]);
        if (Math_Vec3f_StepTo(&self->actor.world.pos, &point, self->speed) < self->speed) {
            self->pointIndex++;
            if (self->pointIndex >= pathCount) {
                Actor_Kill(&self->actor);
            }
        }
    }
}

static InitChainEntry sAlienInitChain[] = {
    ICHAIN_F32(cullingVolumeDistance, 20000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 500, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 600, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 6000, ICHAIN_CONTINUE),
    ICHAIN_VEC3F_DIV1000(scale, 10, ICHAIN_STOP),
};

void EnInvadepohDemo_Alien_Init(EnInvadepohDemo* self, PlayState* play) {
    Actor_ProcessInitChain(&self->actor, sAlienInitChain);
    self->actor.flags = ACTOR_FLAG_UPDATE_CULLING_DISABLED | ACTOR_FLAG_IGNORE_QUAKE | ACTOR_FLAG_MINIMAP_ICON_ENABLED;
    self->objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_UCH);
    if (self->objectSlot < 0) {
        Actor_Kill(&self->actor);
        return;
    }

    self->actionFunc = EnInvadepohDemo_Alien_WaitForObject;
}
}
