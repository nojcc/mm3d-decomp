/* armcc 5.04 b82 matched TU. */
/* FUN_00504a50 (0x504A50): whether the capsule from the two points hits the sphere at +0x50, while it is on.
 * Written from the game's code. */
#include "global.h"

struct Unk504A50Line {
    Vec3f a;
    Vec3f b;
    f32 radius;
};
typedef struct Unk504A50 {
    /* 0x00 */ char unk_00[0x2F];
    /* 0x2F */ u8 flags;
    /* 0x30 */ char unk_30[0x20];
    /* 0x50 */ char sphere[4];
} Unk504A50;

extern "C" {

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

s32 FUN_00504a50(void* a, void* b, Unk504A50* self, Vec3f* from, Vec3f* to, f32 radius) {
    Unk504A50Line line;

    if (!(self->flags & 1)) {
        return 0;
    }
    Vec3f_Set(&line.a, from->x, from->y, from->z);
    line.b = *to;
    line.radius = radius;
    return FUN_00507c94(self->sphere, &line) != 0;
}
}
