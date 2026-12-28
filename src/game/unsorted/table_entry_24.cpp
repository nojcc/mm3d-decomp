/* armcc 5.04 b82 matched TU. */
/* FUN_00146094 (0x146094): the address of entry N (0x24 bytes each) at +0xC of the table the word at +0x30 of
 * Unk63BA7C's CMB file gives the offset of. Written from the game's code.
 * FUN_001460c4 (0x1460C4): the word at +8 of the same table. */
#include "global.h"
#include "grezzo/class_0063ba7c.h"

typedef struct Unk146094Entry {
    /* 0x00 */ char unk_00[0x24];
} Unk146094Entry;

typedef struct Unk146094Table {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 unk_8;
    /* 0xC */ Unk146094Entry entries[1];
} Unk146094Table;

typedef struct Unk146094Obj {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ u32 tableOffset;
} Unk146094Obj;

extern "C" {

Unk146094Entry* FUN_00146094(Unk63BA7C* self, s32 index) {
    Unk146094Obj* obj = (Unk146094Obj*)self->unk_04;

    Unk146094Table* table = (Unk146094Table*)((u8*)obj + obj->tableOffset);

    Unk146094Entry* entries = table->entries;

    return &entries[index];
}

u32 FUN_001460c4(Unk63BA7C* self) {
    Unk146094Obj* obj = (Unk146094Obj*)self->unk_04;
    Unk146094Table* table = (Unk146094Table*)((u8*)obj + obj->tableOffset);

    return table->unk_8;
}
}
