/* RVCT 4.1 b1049 matched TU. */
/* FUN_005c662c (0x5C662C): reads from the file, if everything asked for is there. Written from the game's code. */
#include "global.h"

struct Unk5C662CV {
    virtual s32 v0();
    virtual s32 v1(void* out, s64 pos, void* c, u32 d, u32 e);
};

extern "C" {

s32 FUN_005c662c(void* out, Unk5C662CV* file, s64 pos, void* c, u32 d, u32 e) {
    if (out == NULL || file == NULL || c == NULL) {
        return 0xE0E046BC;
    }
    FUN_0012d64c(0);
    return file->v1(out, pos, c, d, e);
}
}
