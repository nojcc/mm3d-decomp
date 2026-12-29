/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dg/z_en_dg.c.
 * EnDg_IdleMove, with EnDg_MoveAlongPath, EnDg_GetYRotation and EnDg_HasReachedPoint inlined. `this` is `self`. MM3D's:
 * the dog falls only once unk_7E0 has run out and if its action is still this one (0x242E2C to 0x242E68), and barking
 * clears unk_7E0 (0x242EAC). */
#include "game/actors/En_Dg/z_en_dg.h"

extern "C" {

#ifdef NON_MATCHING
// About 25 words off.
static s32 EnDg_HasReachedPoint(EnDg* self, Path* path, s32 pointIndex) {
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

static s16 EnDg_GetYRotation(Path* path, s32 index, Vec3f* pos, f32* distSq) {
    Vec3s* points;
    f32 diffX;
    f32 diffZ;

    if (path != NULL) {
        points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        points = &points[index];
        diffX = points->x - pos->x;
        diffZ = points->z - pos->z;
    } else {
        diffX = 0.0f;
        diffZ = 0.0f;
    }

    *distSq = SQ(diffX) + SQ(diffZ);

    return RAD_TO_BINANG(Math_Atan2F_XY(diffZ, diffX));
}

static void EnDg_MoveAlongPath(EnDg* self, PlayState* play) {
    s16 yRotation;
    f32 distSq;

    if (self->path != NULL) {
        yRotation = EnDg_GetYRotation(self->path, self->currentPoint, &self->actor.world.pos, &distSq);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            yRotation = self->actor.wallYaw;
        }

        Math_SmoothStepToS(&self->actor.world.rot.y, yRotation, 4, 0x3E8, 1);
        self->actor.shape.rot.y = self->actor.world.rot.y;
        if (EnDg_HasReachedPoint(self, self->path, self->currentPoint)) {
            if (self->currentPoint >= (self->path->count - 1)) {
                self->currentPoint = 0;
            } else {
                self->currentPoint++;
            }
        }

        if ((self->index == ENDG_INDEX_SWAMP_SPIDER_HOUSE) ||
            ((self->index == ENDG_INDEX_ROMANI_RANCH) && (play->sceneNum == SCENE_OMOYA))) {
            Math_ApproachF(&self->actor.speed, 1.0f, 0.2f, 1.0f);
        } else if (self->index == ENDG_INDEX_ROMANI_RANCH) {
            Math_ApproachF(&self->actor.speed, 3.5f, 0.2f, 1.0f);
        } else if (play->sceneNum == SCENE_CLOCKTOWER) {
            Math_ApproachF(&self->actor.speed, 3.5f, 0.2f, 1.0f);
        } else if (sRacetrackDogInfo[self->index].textId & 0x11) {
            Math_ApproachF(&self->actor.speed, 1.0f, 0.2f, 1.0f);
        } else {
            Math_ApproachF(&self->actor.speed, 3.5f, 0.2f, 1.0f);
        }
    } else {
        Actor_Kill(&self->actor);
    }
}

void EnDg_IdleMove(EnDg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->actor.velocity.y = 0.0f;
    self->actor.gravity = -3.0f;
    EnDg_MoveAlongPath(self, play);
    Actor_MoveWithGravity(&self->actor);
    if (player->transformation == PLAYER_FORM_HUMAN) {
        EnDg_TryPickUp(self, play);
    }

    EnDg_CheckForBremenMaskMarch(self, play);
    EnDg_PlaySfxWalk(self);
    if ((DECR(self->unk_7E0) == 0) && !(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        if (self->actionFunc == EnDg_IdleMove) {
            self->actionFunc = EnDg_Fall;
        }
    }

    if (DECR(self->timer) == 0) {
        self->timer = FUN_001f7488(20, 20);
        EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_BARK);
        self->unk_7E0 = 0;
        self->actionFunc = EnDg_IdleBark;
    }
}
#endif
}
