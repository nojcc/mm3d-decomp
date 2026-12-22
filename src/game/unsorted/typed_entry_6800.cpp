/* armcc 5.04 b82 matched TU. */
/* FUN_001bd4a4 (0x1BD4A4): the word after whichever of the halfwords at +0x14 and +0x20 is 0x6800. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk1BD4A4Entry {
    /* 0x0 */ u16 type;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ u32 value;
} Unk1BD4A4Entry;

typedef struct Unk1BD4A4 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk1BD4A4Entry unk_14;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ Unk1BD4A4Entry unk_20;
} Unk1BD4A4;

extern "C" {

u32 FUN_001bd4a4(Unk1BD4A4* self) {
    Unk1BD4A4Entry* entry;

    if (self->unk_14.type == 0x6800) {
        entry = &self->unk_14;
    } else if (self->unk_20.type == 0x6800) {
        entry = &self->unk_20;
    } else {
        entry = NULL;
    }
    return entry->value;
}
}
