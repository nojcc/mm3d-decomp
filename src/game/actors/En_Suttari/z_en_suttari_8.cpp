/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Suttari/z_en_suttari.c.
 * func_80BABA90, with EnSuttari_GetDistSqAndOrient and EnSuttari_HasReachedPointForward inlined. `this` is `self`. */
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

static s32 EnSuttari_HasReachedPointForward(EnSuttari* self, Path* path, s32 pointIndex) {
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

void func_80BABA90(EnSuttari* self, s32 arg1, u8 arg2) {
    s16 target;
    f32 dist;

    if (self->paths[arg1] != NULL) {
        target = EnSuttari_GetDistSqAndOrient(self->paths[arg1], self->unk1F4[arg1], &self->actor.world.pos, &dist);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            if (arg2 == 2) {
                self->unk1F4[arg1] = -0x63;
            } else {
                target = self->actor.wallYaw;
            }
        }
        Math_SmoothStepToS(&self->actor.world.rot.y, target, 4, 0x3E8, 1);
        self->actor.shape.rot.y = self->actor.world.rot.y;
        if (EnSuttari_HasReachedPointForward(self, self->paths[arg1], self->unk1F4[arg1])) {
            if (self->unk1F4[arg1] >= (self->paths[arg1]->count - 1)) {
                if (arg2 == 0) {
                    self->unk1F4[arg1] = 0;
                } else {
                    self->unk1F4[arg1] = -0x63;
                }
            } else {
                self->unk1F4[arg1]++;
            }
        }
    }
}
}
