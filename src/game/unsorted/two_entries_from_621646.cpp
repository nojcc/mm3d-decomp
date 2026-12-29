/* armcc 5.04 b82 matched TU. */
/* FUN_0017f804 (0x17F804): sets up the two entries from the table at 0x621646. Written from the game's code. */
#include "global.h"

struct Unk621646 {
    u8 a, b, c;
};

extern "C" {

extern const Unk621646 D_00621646[2];

void FUN_0017f804(Unk198690* self, ZARInfo* zarInfo) {
    u32 i;

    for (i = 0; i < 2; i++) {
        FUN_001983f8(&self->unk_0000, zarInfo, i, D_00621646[i].a, D_00621646[i].b, D_00621646[i].c);
    }
}
}
