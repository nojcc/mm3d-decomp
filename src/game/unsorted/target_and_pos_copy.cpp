/* armcc 5.04 b82. FUN_001dd060 is NON_MATCHING: see the comment on it. */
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

#ifdef NON_MATCHING
// 4 words off: the game copies the position with vldmia and vstmia, armcc with ldm and stm (0x1DD074). It matches
// with the target and position set in a helper that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
s32 FUN_001dd060(Unk1DD060* self, Unk1DD060Out* out) {
    if (self->target == NULL) {
        return false;
    }
    out->target = self->target;
    out->pos = self->pos;
    return true;
}
#endif
}
