/* armcc 5.04 b82 matched TU. */
/* FUN_001dd060 (0x1DD060): gives the target at +0x2DC and its position, or false without one. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk1DD060Out {
    /* 0x0 */ void* target;
    /* 0x4 */ Vec3f pos;
} Unk1DD060Out;

typedef struct Unk1DD060 {
    /* 0x000 */ char unk_000[0x2DC];
    /* 0x2DC */ void* target;
    /* 0x2E0 */ Vec3f pos;
} Unk1DD060;

extern "C" {

static inline void Target_Set(Unk1DD060Out* out, void* target, f32 x, f32 y, f32 z) {
    out->target = target;
    out->pos.x = x;
    out->pos.y = y;
    out->pos.z = z;
}

s32 FUN_001dd060(Unk1DD060* self, Unk1DD060Out* out) {
    if (self->target == NULL) {
        return false;
    }
    Target_Set(out, self->target, self->pos.x, self->pos.y, self->pos.z);
    return true;
}
}
