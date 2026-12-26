/* RVCT 4.1 b1049. */
/* Unk5D0E64's FUN_005d0ec4 (0x5D0EC4): moves a stream's position on, within its size. Written from the game's code. */
#include "sound/archive_stream.h"

#ifdef NON_MATCHING
// 8 words off, registers only: the game keeps the zero in r2 and loads the two fields into r3; armcc swaps them.
s32 Unk5D0E64::FUN_005d0ec4(s32 count) {
    if (count != 0) {
        s64 next = (u32)(pos + count);

        if (next > (u32)size) {
            next = (u32)size;
        } else if (next < 0) {
            next = 0;
        }
        pos = next;
    }
    return pos;
}
#endif
