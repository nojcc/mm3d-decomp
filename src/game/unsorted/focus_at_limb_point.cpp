/* armcc 5.04 b82 matched TU. */
/* FUN_002bba3c (0x2BBA3C): puts the actor's focus at a point of the limb 14. FUN_002bd604 (0x2BD604): puts the
 * actor's focus at a point of the limb 8. FUN_0043f670 (0x43F670): puts the actor's focus at a point of the limb 0.
 * Written from the game's code. */
#include "global.h"

extern "C" {

static inline void Mtx_MultXYZ(MtxF* mtx, f32 x, f32 y, f32 z, Vec3f* dest) {
    Vec3f src;

    src.x = x;
    src.y = y;
    src.z = z;
    FUN_00224540(dest, mtx, &src);
}

void FUN_002bba3c(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    if (limbIndex == 14) {
        Mtx_MultXYZ(mtx, 800.0f, 500.0f, 0.0f, &thisx->focus.pos);
    }
}

void FUN_002bd604(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    if (limbIndex == 8) {
        Mtx_MultXYZ(mtx, 300.0f, 900.0f, 0.0f, &thisx->focus.pos);
    }
}

void FUN_0043f670(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    if (limbIndex == 0) {
        Mtx_MultXYZ(mtx, 40.0f, 1000.0f, 400.0f, &thisx->focus.pos);
    }
}
}
