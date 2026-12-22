/* armcc 5.04 b82 matched TU. */
/* FUN_0015bb38 (0x15BB38): turns a texture format of the file into the one GL takes, and tells whether it is one of
 * those it knows. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0015bb38(u32 format, u32* glFormat, u8* isNative) {
    *isNative = true;
    switch ((u16)format) {
        case 0x6752:
            format = 0x1908;
            break;
        case 0x6754:
            format = 0x1907;
            break;
        case 0x6756:
            format = 0x1906;
            break;
        case 0x6757:
            format = 0x1909;
            break;
        case 0x6758:
            format = 0x190A;
            break;
        case 0x6759:
            format = 0x6700;
            break;
        case 0x675A:
            format = 0x675A;
            break;
        case 0x675B:
            format = 0x675B;
            break;
        case 0x675C:
            format = 0x6040;
            break;
        case 0x675D:
            format = 0x6050;
            break;
        default:
            *glFormat = format;
            *isNative = false;
            return;
    }
    *glFormat = format;
}
}
