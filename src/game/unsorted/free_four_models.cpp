/* FUN_004c2270 (0x4C2270): frees the four model slots its third argument points to through FUN_00208e4c and returns
 * true; the first two arguments are not read (callers 0x32A700 and 0x3A1934). Written from the game's code: no
 * zeldaret counterpart. */
#include "global.h"

extern "C" bool FUN_004c2270(void* arg0, void* arg1, void** models) {
    s32 i;

    for (i = 0; i < 4; i++) {
        FUN_00208e4c(&models[i]);
    }
    return true;
}
