/* armcc 5.04 b82 matched TU. */
/* FUN_001894f8 (0x1894F8): asks for a distortion of type 2 for a time given at 20 frames a second. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_001894f8(s32 duration) {
    sDistortionRequest.timer = (s32)(duration * 3.0f * 0.5f + 0.5f);
    sDistortionRequest.state = 2;
}
}
