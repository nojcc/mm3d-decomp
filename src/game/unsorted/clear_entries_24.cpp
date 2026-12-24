/* armcc 5.04 b82 matched TU. */
/* FUN_001617f0 (0x1617F0): clears every entry of the list, then the draw flags. Written from the game's code. */
#include "global.h"

struct Unk1617F0E {
    char x[0x24];
};
struct Unk1617F0 {
    u32 a;
    u32 count;
    Unk1617F0E entries[1];
};

extern "C" {

void FUN_001617f0(Unk1617F0* self) {
    u32 i;

    for (i = 0; i < self->count; i++) {
        FUN_00161294(&self->entries[i]);
    }
    self->count = 0;
    D_006A0158.unk_8 = 1;
    D_006A0158.unk_0 = 0;
}
}
