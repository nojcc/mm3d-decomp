/* armcc 5.04 b82 matched TU. */
/* FUN_00183490 (0x183490): once the object is set up, hands two numbers and the weight between them to its part at
 * +0x290, and their quarters within 24 to FUN_00198690. Written from the game's code. */
#include "unk_198690.h"

extern "C" {

void FUN_00183490(Unk198690* self, u32 arg1, u32 a, u32 b, f32 weight) {
    if (self->unk_440E) {
        FUN_001971d8(&self->unk_0290, arg1, a, b, weight);
        FUN_00198690(self, a % 24 / 4, b % 24 / 4, weight);
    }
}
}
