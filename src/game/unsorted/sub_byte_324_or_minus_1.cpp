/* armcc 5.04 b82 matched TU. */
/* Unk122C00::FUN_001272a8 (0x1272A8): the signed byte at +0x324 of the object at +0 when the byte at +4 is set, else
 * -1. FUN_001112f8 (image_helper_2.cpp) calls it after encoding a picture. Written from the game's code. */
#include "unk_imagehelper.h"

s32 Unk122C00::FUN_001272a8() {
    if (!unk_04) {
        return -1;
    }
    return unk_00->unk_324;
}
