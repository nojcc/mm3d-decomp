/* RVCT 4.1 b1049 matched TU. */
/* FUN_00241c58 (0x241C58): clears two words. The constructor of the array elements in FUN_005d8280 and FUN_0061b1c8,
 * whose addresses those hand to __aeabi_vec_ctor_nocookie_nodtor. Written from the game's code. */
#include "global.h"

struct Unk241C58 {
    Unk241C58(void* unk_0, void* unk_4) : unk_0(unk_0), unk_4(unk_4) {
    }

    /* 0x0 */ void* unk_0;
    /* 0x4 */ void* unk_4;
};

extern "C" {

void FUN_00241c58(Unk241C58* self) {
    *self = Unk241C58(NULL, NULL);
}
}
