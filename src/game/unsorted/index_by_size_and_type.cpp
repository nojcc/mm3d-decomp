/* armcc 5.04 b82 matched TU. */
/* FUN_00141818 (0x141818): a number for a component count and a type (as size_by_type_1400.cpp has them), four numbers
 * to each count. The game tests 0x1403 before 0x1402 (0x14185C, 0x141860). What the numbers are for is not known.
 * Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00141818(s32 size, u32 type) {
    switch (size) {
        case 1:
            if (type == 0x1400) {
                return 0;
            }
            if (type == 0x1401) {
                return 1;
            }
            if (type == 0x1403 || type == 0x1402) {
                return 2;
            }
            if (type == 0x1406) {
                return 3;
            }
            break;
        case 2:
            if (type == 0x1400) {
                return 4;
            }
            if (type == 0x1401) {
                return 5;
            }
            if (type == 0x1403 || type == 0x1402) {
                return 6;
            }
            if (type == 0x1406) {
                return 7;
            }
            break;
        case 3:
            if (type == 0x1400) {
                return 8;
            }
            if (type == 0x1401) {
                return 9;
            }
            if (type == 0x1403 || type == 0x1402) {
                return 10;
            }
            if (type == 0x1406) {
                return 11;
            }
            break;
        default:
            if (type == 0x1400) {
                return 12;
            }
            if (type == 0x1401) {
                return 13;
            }
            if (type == 0x1403 || type == 0x1402) {
                return 14;
            }
            if (type == 0x1406) {
                return 15;
            }
            break;
    }
    return 0;
}
}
