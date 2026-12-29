/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Suttari/z_en_suttari.c.
 * func_80BADF3C, with func_80BABB90, EnSuttari_GetDistSqAndOrient and EnSuttari_HasReachedPointReverse inlined. `this`
 * is `self`. MM3D's: the speed goes to 2 / 3 of mm's (0x317474), and it sets unk_B30 (0x31744C) where mm moves the
 * thief itself. */
#include "game/actors/En_Suttari/z_en_suttari.h"

extern "C" {

static s16 EnSuttari_GetDistSqAndOrient(Path* path, s32 index, Vec3f* pos, f32* distSq) {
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

static s32 EnSuttari_HasReachedPointReverse(EnSuttari* self, Path* path, s32 pointIndex) {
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
        diffX = points[0].x - points[1].x;
        diffZ = points[0].z - points[1].z;
    } else if (index == (count - 1)) {
        diffX = points[count - 2].x - points[count - 1].x;
        diffZ = points[count - 2].z - points[count - 1].z;
    } else {
        diffX = points[index - 1].x - points[index + 1].x;
        diffZ = points[index - 1].z - points[index + 1].z;
    }

    Math3D_RotateXZPlane(&point, RAD_TO_BINANG(FUN_001e4d68(diffX, diffZ)), &px, &pz, &d);

    if (((px * self->actor.world.pos.x) + (pz * self->actor.world.pos.z) + d) > 0.0f) {
        reached = true;
    }

    return reached;
}

static void func_80BABB90(EnSuttari* self, s32 arg1) {
    s16 target;
    f32 sp30;

    if (self->paths[arg1] != NULL) {
        target = EnSuttari_GetDistSqAndOrient(self->paths[arg1], self->unk1F4[arg1], &self->actor.world.pos, &sp30);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            target = self->actor.wallYaw;
        }
        Math_SmoothStepToS(&self->actor.world.rot.y, target, 1, 0xBB8, 0);
        self->actor.shape.rot.y = self->actor.world.rot.y;
        if (EnSuttari_HasReachedPointReverse(self, self->paths[arg1], self->unk1F4[arg1])) {
            if (self->unk1F4[arg1] <= 0) {
                self->unk1F4[arg1] = -0x63;
            } else {
                self->unk1F4[arg1]--;
            }
        }
    }
}

void func_80BADF3C(EnSuttari* self, PlayState* play) {
    func_80BABB90(self, 0);
    if (self->unk1F4[0] == -0x63) {
        Actor_Kill(&self->actor);
    }
    self->unk3F2 = self->headRot.y;
    if (DECR(self->unk3F6) == 0) {
        Math_ApproachF(&self->actor.speed, 6.0f * 2 / 3, 0.2f, 0.5f);
    }
    self->unk_B30 = true;
}
}
