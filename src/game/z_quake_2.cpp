/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_quake.c. Distortion_RemoveRequest (0x183474) and Distortion_Request (0x1839E8) sit far from the rest of
 * z_quake.c in the game, so they are their own unit; sDistortionRequest is defined in src/game/z_quake.cpp, whose
 * DistortionRequest this repeats. Bodies unchanged. */
#include "global.h"

extern "C" {

typedef struct DistortionRequest {
    /* 0x0 */ PlayState* play;
    /* 0x4 */ s32 type;
    /* 0x8 */ s16 timer;
    /* 0xA */ s16 state;
} DistortionRequest; // size = 0xC

extern DistortionRequest sDistortionRequest;

void Distortion_RemoveRequest(u32 type) {
    if (sDistortionRequest.type == type) {
        sDistortionRequest.type = 0;
    }
}

void Distortion_Request(s32 type) {
    if (sDistortionRequest.type < type) {
        sDistortionRequest.type = type;
    }
}
}
