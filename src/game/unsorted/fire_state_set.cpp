/* armcc 5.04 b82 matched TU. */
/* FUN_003d8294 (0x3D8294): as mm's FireObj_SetState: sets a flame's state, its scale and the step its size changes
 * by. Written from the game's code. CopyF32 copies a float where the game's bytes copy it through a core register
 * (CONTRIBUTING section 6). */
#include "global.h"

typedef struct FireObj {
    /* 0x00 */ Vec3f position;
    /* 0x0C */ f32 size;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ f32 xScale;
    /* 0x18 */ f32 yScale;
    /* 0x1C */ f32 dynamicSize;
    /* 0x20 */ f32 dynamicSizeStep;
    /* 0x24 */ u8 state;
} FireObj;

#define FIRE_STATE_FULLY_LIT 2
#define FIRE_STATE_NOT_LIT 3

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
