// The class whose vtable address point is 0x63BE0C. Slot 14 finds a 0x300-byte block past a word-aligned table at 0x40.
// No assert string names it.
#ifndef MM3D_CLASS_0063BE0C_H
#define MM3D_CLASS_0063BE0C_H

#include "global.h"

struct Unk63BE0CBlock {
    /* 0x000 */ char unk_000[0x300];
}; // size = 0x300

struct Unk63BE0C {
    s32 FUN_006107ac();             // 0x6107AC: the table's length, summed from its entries
    Unk63BE0CBlock* FUN_00610980(); // [14] 0x610980

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x38];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ void* unk_40; // the table; it starts at the next word boundary
};

#endif
