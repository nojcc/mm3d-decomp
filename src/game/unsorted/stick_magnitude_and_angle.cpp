/* armcc 5.04 b82. FUN_001efa00 is NON_MATCHING: see the comment on it. */
/* FUN_001efa00 (0x1EFA00): mm's Lib_GetControlStickData: how far the stick is held, up to 60, and its angle. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk1EFA00 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 stickX;
    /* 0x44 */ f32 stickY;
} Unk1EFA00; // size = 0x48

extern "C" {

#ifdef NON_MATCHING
// 9 words off. It matches with the stick read through two getters that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void FUN_001efa00(f32* outMagnitude, s16* outAngle, Unk1EFA00* input) {
    f32 relX = (s32)input->stickX;
    f32 relY = (s32)input->stickY;

    *outMagnitude = sqrtf(SQ(relX) + SQ(relY));
    *outMagnitude = (60.0f < *outMagnitude) ? 60.0f : *outMagnitude;
    if (*outMagnitude > 0.0f) {
        *outAngle = Math_Atan2S_XY(relY, -relX);
    } else {
        *outAngle = 0;
    }
}
#endif
}
