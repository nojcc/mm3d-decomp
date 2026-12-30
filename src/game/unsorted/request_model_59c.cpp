/* armcc 5.04 b82 matched TU. */
/* FUN_005a1c1c (0x5A1C1C): makes the model of a new request, or keeps the request's index unless it is the current one.
 * Written from the game's code. */
#include "global.h"
#include "unk_17f1f4.h"
#include "unk_5a1cf0.h"

extern "C" {

void FUN_005a1c1c(Unk5A1CF0* self, s32 index) {
    switch (self->unk_159) {
        case 0:
            self->unk_13C = new Unk1D7194();
            self->unk_159 = 2;
            break;
        case 1:
            self->unk_157 = index;
            break;
        case 2:
            if (self->unk_156 != (u8)index) {
                self->unk_157 = index;
            }
            break;
    }
}
}
