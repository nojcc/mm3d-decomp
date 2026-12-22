/* armcc 5.04 b82 matched TU. */
/* FUN_001bd62c (0x1BD62C): copies the first four values of its table, -1 for the ones it does not have. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk1BD62CTable {
    /* 0x0 */ u32 count;
    /* 0x4 */ s32 values[4];
} Unk1BD62CTable;

typedef struct Unk1BD62C {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 offset;

    Unk1BD62CTable* GetTable() {
        return (Unk1BD62CTable*)((char*)this + offset);
    }
} Unk1BD62C;

extern "C" {

void FUN_001bd62c(Unk1BD62C* self, s32* out) {
    Unk1BD62CTable* table = self->GetTable();

    if (table->count <= 0) {
        out[0] = -1;
    } else {
        out[0] = table->values[0];
    }
    if (table->count <= 1) {
        out[1] = -1;
    } else {
        out[1] = table->values[1];
    }
    if (table->count <= 2) {
        out[2] = -1;
    } else {
        out[2] = table->values[2];
    }
    if (table->count <= 3) {
        out[3] = -1;
    } else {
        out[3] = table->values[3];
    }
}
}
