/* RVCT 4.1 b1049 matched TU. */
/* FUN_0015193c (0x15193C): grows the heap to a page boundary, and reports a failure. No assert string names the
 * file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/error.h"

typedef struct Unk15193C {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u32 unk_08;
} Unk15193C;

extern "C" {

void FUN_0015193c(Unk15193C* self, u32 size) {
    if (FUN_00162258() != 0 && self->unk_08 == 0) {
        if (FUN_00162278(self, (size + 0xFFF) / 0x1000 * 0x1000) == 0) {
            FUN_0017a9c8(0xD8601837);
        }
    }
}
}
