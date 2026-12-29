/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Scopecrow/z_en_scopecrow.c.
 * func_80BCD640, with func_80BCD1AC, func_80BCD2BC, EnScopecrow_HasReachedPoint and func_80BCD4D0 inlined. `this` is
 * `self`. MM3D's: Actor_SpawnAsChildAndCutscene takes one more argument (0x2BA460), and unk_648 grows by 0xAAB
 * (0x2BA4B0), 2 / 3 of mm's. */
#include "game/actors/En_Scopecrow/z_en_scopecrow.h"

extern "C" {

#ifdef NON_MATCHING
#define ACTOR_EN_SC_RUPPE 0x1E9

// About 28 words off.
static s32 func_80BCD1AC(s16 arg0) {
    switch (arg0) {
        case 0:
            if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(53, 0x04))) {
                SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(53, 0x04));
                return true;
            }
            break;

        case 1:
            if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(53, 0x80))) {
                SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(53, 0x80));
                return true;
            }
            break;

        case 2:
            if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(54, 0x01))) {
                SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(54, 0x01));
                return true;
            }
            break;

        case 3:
            if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(54, 0x02))) {
                SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(54, 0x02));
                return true;
            }
            break;

        case 4:
            if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(54, 0x04))) {
                SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(54, 0x04));
                return true;
            }
            break;

        case 5:
            if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(54, 0x08))) {
                SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(54, 0x08));
                return true;
            }
            break;
    }

    return false;
}

static void func_80BCD2BC(EnScopecrow* self, PlayState* play) {
    Actor_SpawnAsChildAndCutscene(&play->actorCtx, play, ACTOR_EN_SC_RUPPE, self->actor.world.pos.x,
                                  self->actor.world.pos.y, self->actor.world.pos.z, self->actor.shape.rot.x,
                                  self->actor.shape.rot.y, self->actor.shape.rot.z, self->actor.params,
                                  self->actor.csId, self->actor.halfDaysBits, NULL, 1);
}

static s32 EnScopecrow_HasReachedPoint(EnScopecrow* self, Path* path, s32 pointIndex) {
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

static f32 func_80BCD4D0(Path* path, s32 count, Vec3f* arg2, Vec3s* arg3) {
    Vec3s* temp;
    Vec3f sp20;
    Vec3s* points;

    if (path != NULL) {
        temp = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        points = temp + count;

        sp20.x = points->x;
        sp20.y = points->y;
        sp20.z = points->z;
    }

    arg3->y = Math_Vec3f_Yaw(arg2, &sp20);
    arg3->x = Math_Vec3f_Pitch(arg2, &sp20);
    return sp20.y - arg2->y;
}

void func_80BCD640(EnScopecrow* self, PlayState* play) {
    Vec3s sp30;

    if (self->path != NULL) {
        func_80BCD4D0(self->path, self->unk_5D0, &self->actor.world.pos, &sp30);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            sp30.y = self->actor.wallYaw;
        }

        Math_SmoothStepToS(&self->actor.world.rot.y, sp30.y, 4, 0x3E8, 1);
        self->actor.shape.rot.y = self->actor.world.rot.y;
        Math_SmoothStepToS(&self->actor.world.rot.x, -sp30.x, 4, 0x3E8, 1);

        if (EnScopecrow_HasReachedPoint(self, self->path, self->unk_5D0)) {
            if ((self->unk_5D0 == self->unk_646) && func_80BCD1AC(self->unk_644)) {
                func_80BCD2BC(self, play);
            }

            if (self->unk_5D0 >= (self->path->count - 1)) {
                Actor_Kill(&self->actor);
            } else {
                self->unk_5D0++;
            }
        }
    }

    Math_ApproachF(&self->actor.speed, 6.0f, 0.2f, 1.0f);
    Actor_MoveWithoutGravity(&self->actor);
    self->unk_648 += 0xAAB;
    self->actor.shape.yOffset = Math_SinS(self->unk_648) * 500.0f;
}
#endif
}
