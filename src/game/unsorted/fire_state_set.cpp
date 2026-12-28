/* armcc 5.04 b82 matched TU. */
/* FUN_003d8294 (0x3D8294): as mm's FireObj_SetState: sets a flame's state, its scale and the step its size changes
 * by. Written from the game's code. CopyF32 copies a float where the game's bytes copy it through a core register
 * (CONTRIBUTING section 6). */
#include "z_fireobj.h"

extern "C" {

void FUN_003d8294(FireObj* fire, u8 newState, f32 dynamicSizeStep) {
    fire->state = newState;
    if (fire->state == FIRE_STATE_NOT_LIT) {
        fire->xScale = fire->yScale = 0.0f;
        fire->dynamicSize = 0.0f;
    } else if (fire->state == FIRE_STATE_FULLY_LIT) {
        CopyF32(&fire->yScale, &fire->size);
        CopyF32(&fire->xScale, &fire->yScale);
        fire->dynamicSize = 1.0f;
    }
    fire->dynamicSizeStep = dynamicSizeStep;
}
}
