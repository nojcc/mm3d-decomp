/* armcc 5.04 b82 matched TU. */
/* FUN_00177bb4 (0x177BB4): steps a value toward a target by a part of the difference, up to a limit, scaled for 30
 * frames a second as z_lib.cpp's are (STEP_30FPS). Play_Update calls it (0x15FF5C, 0x15FF74). Written from the game's
 * code: no zeldaret counterpart. */
#include "global.h"

#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

void FUN_00177bb4(s32* value, s32 target, s32 scale, s32 maxStep) {
    s32 step = (target - *value) / scale;

    if (step > maxStep) {
        *value += STEP_30FPS(maxStep);
    } else if (step < -maxStep) {
        *value -= STEP_30FPS(maxStep);
    } else {
        *value += STEP_30FPS(step);
    }
}
}
