/* armcc 5.04 b82 NON_MATCHING. */
/* func_0014E060 (0x14DF18), which Effect_Init calls last: fills in the effects' index strips and texture coordinates.
 * Written from the game's code; mm has nothing like it. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// About 39 words off.
void func_0014E060(PlayState* play) {
    s32 i;
    s32 j;
    u16* idx;
    f32* uv;

    idx = D_0066AC9C;
    for (i = 0; i < 120; i++) {
        for (j = 0; j < 4; j++) {
            *idx++ = i * 2 + j;
        }
        *idx++ = i * 2 + 3;
        *idx++ = i * 2 + 2;
    }

    idx = D_0066B23C;
    for (i = 0; i < 30; i++) {
        for (j = 0; j < 4; j++) {
            *idx++ = i * 4 + j;
        }
        *idx++ = i * 4 + 3;
        *idx++ = i * 4 + 4;
    }

    uv = D_00797B24;
    *uv++ = 0.0f;
    *uv++ = 1.0f;
    *uv++ = 0.0f;
    *uv++ = 0.0f;
    for (i = 1; i < 60; i++) {
        *uv++ = 1.0f;
        *uv++ = 1.0f;
        *uv++ = 1.0f;
        *uv++ = 0.0f;
    }

    uv = D_00797EE4;
    for (i = 0; i < 106; i++) {
        *uv++ = i;
        *uv++ = 1.0f;
        *uv++ = i;
        *uv++ = 0.0f;
    }

    idx = D_00798584;
    for (i = 0; i < 25; i++) {
        for (j = 0; j < 5; j++) {
            *idx++ = i * 5 + j;
            *idx++ = i * 5 + 5 + j;
        }
        if (i != 24) {
            *idx++ = i * 5 + 9;
            *idx++ = i * 5 + 5;
        }
    }
}
#endif
}
