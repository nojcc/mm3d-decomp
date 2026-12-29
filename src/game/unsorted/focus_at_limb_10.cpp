/* armcc 5.04 b82. */
/* FUN_002bc70c (0x2BC70C) is NON_MATCHING: see the comment on it. Written from the game's code; mm's EnHs_PostLimbDraw
 * has the same body. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// The PostLimbDraw: keeps the head's place in the focus. 8 words off: the registers
// that keep the arguments, and the static's addresses, which only the build knows.
void FUN_002bc70c(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    static Vec3fCtor D_8095393C(300.0f, 1000.0f, 0.0f);

    if (limbIndex == 10) {
        FUN_00224540(&thisx->focus.pos, mtx, &D_8095393C);
    }
}
#endif
}
