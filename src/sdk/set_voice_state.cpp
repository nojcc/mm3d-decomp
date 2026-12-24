/* RVCT 4.1 b1049 matched TU. */
/* FUN_001d68b8 (0x1D68B8): sets the voice's state, and tells the sound processor's voices. Written from the game's
 * code. */
#include "global.h"
#include "unk_voices.h"

struct Unk1D68B8 {
    u32 id;
    char unk_04[8];
    u8 unk_0C;
    u8 state;
};

extern "C" {

void FUN_001d68b8(Unk1D68B8* self, u32 state) {
    self->state = state;
    switch (state) {
        case 0:
            break;
        case 1:
            FUN_001d9928(&D_007C1754, self->id);
            self->unk_0C = 0;
            FUN_001d9a30(&D_007C1754, self->id);
            break;
        case 2:
            FUN_001d9928(&D_007C1754, self->id);
            break;
    }
}
}
