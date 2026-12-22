/* armcc 5.04 b82 matched TU. */
/* FUN_0060eec0 (0x60EEC0): the address of entry N (12 bytes each) of the array at +0x10, where N is the halfword at
 * +6. FUN_0060ee54 (0x60EE54): the address of entry N (12 bytes each) of the array at +0x10, where N is the sum of
 * the halfwords at +6 and +8. Written from the game's code. */
#include "global.h"

typedef struct Unk60EEC0Entry {
    /* 0x0 */ char unk_0[0xC];
} Unk60EEC0Entry;

typedef struct Unk60EEC0 {
    /* 0x00 */ char unk_00[0x6];
    /* 0x06 */ u16 index;
    /* 0x08 */ char unk_08[0x8];
    /* 0x10 */ Unk60EEC0Entry entries[1];
} Unk60EEC0;

typedef struct Unk60EE54Entry {
    /* 0x0 */ char unk_0[0xC];
} Unk60EE54Entry;

typedef struct Unk60EE54 {
    /* 0x00 */ char unk_00[0x6];
    /* 0x06 */ u16 unk_6;
    /* 0x08 */ u16 unk_8;
    /* 0x0A */ char unk_0A[0x6];
    /* 0x10 */ Unk60EE54Entry entries[1];
} Unk60EE54;

extern "C" {

Unk60EEC0Entry* FUN_0060eec0(Unk60EEC0* self) {
    Unk60EEC0Entry* entries = self->entries;

    return &entries[self->index];
}

Unk60EE54Entry* FUN_0060ee54(Unk60EE54* self) {
    Unk60EE54Entry* entries = self->entries;

    return &entries[self->unk_6 + self->unk_8];
}
}
