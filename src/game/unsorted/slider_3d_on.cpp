/* armcc 5.04 b82 matched TU. */
/* FUN_0061c08c (0x61C08C): whether the 3D slider is up and the display is not in 2D. Written from the game's code. */
#include "grezzo/class_0063bc30.h"

#define OS_SHARED_3D (*(volatile f32*)0x1FF81080)
#define OS_SHARED_3D_LED (*(volatile u8*)0x1FF81084)

extern "C" {

s8 FUN_0061c08c(void) {
    if (OS_SHARED_3D_LED != 0 || OS_SHARED_3D <= 0.0f) {
        return false;
    }
    return true;
}
}
