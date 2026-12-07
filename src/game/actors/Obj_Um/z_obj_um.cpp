/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Um/z_obj_um.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: an empty path returns
 * sp3C (0 there, as mm's 0), the last-point test is pointIndex == count - 1 (mm's pointIndex + 1 == count), and the
 * donkey is read as the Actor it is. ObjUm_RotatePlayerView is static (MM3D inlines it). The Lib_SegmentedToVirtual
 * call is the one word armlink turns into a nop. */
#include "game/actors/Obj_Um/z_obj_um.h"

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
}
