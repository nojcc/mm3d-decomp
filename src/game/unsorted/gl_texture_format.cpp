/* armcc 5.04 b82 matched TU. */
/* FUN_0015bb38 (0x15BB38): turns a texture format of the file into the one GL takes, and tells whether it is one of
 * those it knows. FUN_00169360 (0x169360): numbers the pair of GL format and type of a texture, with 0 for a pair it
 * does not know. Written from the game's code. */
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

u32 FUN_00169360(u32 format, u32 type) {
    switch (format) {
        case 0x1908:
        case 0x6752:
            switch (type) {
                case 0x1401:
                    return 0;
                case 0x8033:
                    return 4;
                case 0x8034:
                    return 2;
            }
            break;
        case 0x1907:
        case 0x6754:
            switch (type) {
                case 0x1401:
                    return 1;
                case 0x8363:
                    return 3;
            }
            break;
        case 0x190A:
        case 0x6758:
            switch (type) {
                case 0x1401:
                    return 5;
                case 0x6760:
                    return 9;
            }
            break;
        case 0x1909:
        case 0x6757:
            switch (type) {
                case 0x1401:
                    return 7;
                case 0x6761:
                    return 10;
            }
            break;
        case 0x1906:
        case 0x6756:
            switch (type) {
                case 0x1401:
                    return 8;
                case 0x6761:
                    return 11;
            }
            break;
        case 0x6700:
        case 0x6759:
            return 6;
        case 0x675A:
            return 12;
        case 0x675B:
            return 13;
    }
    return 0;
}
}
