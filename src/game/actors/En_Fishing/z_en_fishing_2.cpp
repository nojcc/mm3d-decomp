/* armcc 5.04 b82 matched TU. */
/* EnFishing_SpawnDustSplash (0x24A2B8): starts a splash of dust in the first free entry. Written from the game's code.
 */
#include "global.h"

struct Unk24A2B8Effect {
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

void EnFishing_SpawnDustSplash(Vec3f* projectedPos, void* effects, Vec3f* pos, Vec3f* velocity, f32 scale) {
    Unk24A2B8Effect* effect = (Unk24A2B8Effect*)effects;
    Vec3f accel;
    s16 i;
    accel.x = 0.0f;
    accel.y = -1.0f;
    accel.z = 0.0f;
    i = 0;
    while (true) {
        if (i >= 100) {
            break;
        }
        if (effect->kind == 0) {
            effect->kind = 2;
            CopyVec3f(&effect->pos, pos);
            CopyVec3f(&effect->velocity, velocity);
            CopyVec3f(&effect->accel, &accel);
            effect->alpha = (s16)Rand_ZeroFloat(100.0f) + 100;
            effect->scale = scale;
            return;
        }
        effect++;
        i++;
    }
}
}
