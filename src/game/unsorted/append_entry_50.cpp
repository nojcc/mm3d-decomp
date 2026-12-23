/* armcc 5.04 b82 matched TU. */
/* FUN_00159fdc (0x159FDC): adds an entry to the list if there is room. Written from the game's code. */
#include "global.h"

typedef struct Unk159FDCEntry {
    /* 0x00 */ s32 unk_0;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ s32 unk_8;
    /* 0x0C */ s32 unk_C;
    /* 0x10 */ MtxF mtx;
} Unk159FDCEntry;

typedef struct Unk159FDC {
    /* 0x000 */ char unk_000[0x10];
    /* 0x010 */ Unk159FDCEntry entries[45];
    /* 0xB50 */ char unk_B50[0x18];
    /* 0xB68 */ u32 count;
    /* 0xB6C */ u32 base;
} Unk159FDC;

extern "C" {

bool FUN_00159fdc(Unk159FDC* self, const Unk159FDCEntry* src) {
    if (85 - (self->base + self->count * 4) < 4u) {
        return false;
    }
    Unk159FDCEntry* entries = self->entries;
    Unk159FDCEntry* entry = &entries[self->count];
    entry->unk_0 = src->unk_0;
    entry->unk_4 = src->unk_4;
    entry->unk_8 = src->unk_8;
    entry->unk_C = src->unk_C;
    FUN_001fe8a0(&entry->mtx, &src->mtx);
    self->count++;
    return true;
}
}
