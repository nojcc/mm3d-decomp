/* armcc 5.04 b82 matched TU. */
/* FUN_0026ed58 (0x26ED58): starts a ripple in the first free entry. Written from the game's code. */
#include "global.h"

struct Unk26ED58Effect {
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel;
    u8 kind;
    u8 timer;
    char p[4];
    s16 alpha;
    s32 unk_2C;
    f32 scale;
    f32 targetScale;
    char p2[8];
};
static inline void CopyVec3f(Vec3f* dst, const Vec3f* src) {
    CopyF32(&dst->x, &src->x);
    CopyF32(&dst->y, &src->y);
    CopyF32(&dst->z, &src->z);
}

extern "C" {

void FUN_0026ed58(Vec3f* projectedPos, Unk26ED58Effect* effect, Vec3f* pos, f32 scale) {
    Vec3f accel;
    s16 i;
    accel.x = 0.0f;
    accel.y = 0.05f;
    accel.z = 0.0f;
    for (i = 0; i < 90; i++) {
        if (effect->kind == 0) {
            effect->kind = 3;
            CopyVec3f(&effect->pos, pos);
            CopyVec3f(&effect->velocity, &gZeroVec3f);
            CopyVec3f(&effect->accel, &accel);
            effect->alpha = 255;
            effect->timer = 0;
            effect->scale = scale;
            effect->targetScale = scale * 2.0f;
            break;
        }
        effect++;
    }
}
}
