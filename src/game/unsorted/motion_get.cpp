/* armcc 5.04 b82 matched TU. */
/* Motion_Get (0x1F57B8): the one motion state, a function-local static. Written from the game's code. */
#include "global.h"
#include "z3Dinput.h"

struct MotionStateCtor : MotionState {
    MotionStateCtor() {
        reader = NULL;
        yawScale = 1.0f;
        pitchScale = 1.0f;
        reset = false;
        resetDone = false;
        valid = false;
    }
};

extern "C" {

MotionState* Motion_Get(void) {
    static MotionStateCtor gMotionState;

    return &gMotionState;
}
}
