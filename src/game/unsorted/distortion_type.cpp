/* armcc 5.04 b82 matched TU. */
/* FUN_00188100 (0x188100): returns sDistortionRequest's type as an s16, as mm's Distortion_GetType does
 * (Camera_Update calls it). DistortionRequest repeats z_quake.cpp's, as z_quake_2.cpp does. Written from the game's
 * code. */
#include "global.h"

extern "C" {

typedef struct DistortionRequest {
    /* 0x0 */ PlayState* play;
    /* 0x4 */ s32 type;
    /* 0x8 */ s16 timer;
    /* 0xA */ s16 state;
} DistortionRequest; // size = 0xC

extern DistortionRequest sDistortionRequest;

s16 FUN_00188100(void) {
    return sDistortionRequest.type;
}
}
