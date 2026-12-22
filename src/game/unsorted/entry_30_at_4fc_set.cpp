/* armcc 5.04 b82 matched TU. */
/* FUN_005a95b0 (0x5A95B0): whether the first word of entry N (0x30 bytes each) of the array at +0x4FC is set. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk5A95B0Entry {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ char unk_04[0x2C];
} Unk5A95B0Entry;

typedef struct Unk5A95B0 {
    /* 0x000 */ char unk_000[0x4FC];
    /* 0x4FC */ Unk5A95B0Entry entries[1];
} Unk5A95B0;

extern "C" {

bool FUN_005a95b0(Unk5A95B0* self, s32 index) {
    return self->entries[index].unk_00 != NULL;
}
}
