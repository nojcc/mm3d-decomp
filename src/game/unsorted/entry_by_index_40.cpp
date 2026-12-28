/* armcc 5.04 b82 matched TU. */
/* FUN_0060a7d0 (0x60A7D0): the word at +4 of the 8-byte entry the signed halfword at +0x40 picks. FUN_0060a7e0
 * (0x60A7E0): the halfword at +2 of the 8-byte entry the signed halfword at +0x40 picks. FUN_0060a7fc (0x60A7FC):
 * the byte at +1 of the 8-byte entry the signed halfword at +0x40 picks. FUN_0060a7f0 (0x60A7F0): the byte at +0 of
 * that entry. Written from the game's code. */
#include "global.h"

typedef struct Unk60A7D0Entry {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ u32 unk_4;
} Unk60A7D0Entry;

typedef struct Unk60A7D0 {
    /* 0x00 */ Unk60A7D0Entry entries[8];
    /* 0x40 */ s16 index;
} Unk60A7D0;

extern "C" {

u8 FUN_0060a7f0(Unk60A7D0* self) {
    return self->entries[self->index].unk_0;
}

u32 FUN_0060a7d0(Unk60A7D0* self) {
    return self->entries[self->index].unk_4;
}

u16 FUN_0060a7e0(Unk60A7D0* self) {
    return self->entries[self->index].unk_2;
}

u8 FUN_0060a7fc(Unk60A7D0* self) {
    return self->entries[self->index].unk_1;
}
}
