/* armcc 5.04 b82 matched TU. */
/* FUN_005e2fb8 (0x5E2FB8): the shared zero position, by a constructor. Written from the game's code. */
#include "global.h"

struct Unk5E2FB8 {
    f32 x, y, z;
    Unk5E2FB8(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {
    }
};

extern "C" {

Unk5E2FB8* FUN_005e2fb8(void) {
    static Unk5E2FB8 zero(0.0f, 0.0f, 0.0f);

    return &zero;
}
}
