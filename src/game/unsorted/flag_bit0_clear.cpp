/* FUN_0016e674 (0x16E674): whether bit 0 of the byte its second argument points to is clear; Play_Update passes
 * &play->unk_0AAC, and the first argument is not read. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

extern "C" bool FUN_0016e674(PlayState* play, u8* flags) {
    if (*flags & 1) {
        return false;
    }
    return true;
}
