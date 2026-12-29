/* armcc 5.04 b82. */
/* Motion_Reset (0x228C4C) is NON_MATCHING: 2 words off, the order of loading 1 and 0.0f (0x228C4C). Written from the
 * game's code. */
#include "z3Dinput.h"
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
void Motion_Reset(MotionState* motion) {
    motion->reset = 1;
    motion->pitch = 0.0f;
    motion->yaw = 0.0f;
    motion->roll = 0.0f;
    motion->direction[0] = 0.0f;
    motion->direction[1] = 0.0f;
    motion->direction[2] = 0.0f;
    motion->reference[0] = 0.0f;
    motion->reference[1] = 0.0f;
    motion->reference[2] = 0.0f;
    Motion_Update(motion);
}
#endif
}
