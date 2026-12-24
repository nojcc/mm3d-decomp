/* armcc 5.04 b82 matched TU. */
/* FUN_00120e14 (0x120E14): a 64-bit position. Written from the game's code. */
#include "global.h"

struct Unk120E14V {
    virtual s32 v0(void* out, s64 pos, void* c, u32 d);
};

extern "C" {

s32 FUN_00120e14(void* out, Unk120E14V* file, s64 pos, void* c, u32 d) {
    if (file == NULL || c == NULL) {
        return 0xE0E046BC;
    }
    FUN_0012d64c(1);
    return file->v0(out, pos, c, d);
}
}
