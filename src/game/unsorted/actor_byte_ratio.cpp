/* armcc 5.04 b82 matched TU. */
/* A ratio of two of MM3D's actor bytes that 21 actors call: unk_1EE over unk_1EF, with 10 for an unset unk_1EF.
 * Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"

extern "C" {

f32 FUN_003e2dc8(Actor* actor) {
    s32 divisor = actor->unk_1EF;

    if (divisor == 0) {
        divisor = 10;
    }
    return actor->unk_1EE / (f32)divisor;
}
}
