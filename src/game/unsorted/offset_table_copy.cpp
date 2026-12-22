/* armcc 5.04 b82 matched TU. */
/* FUN_0018044c (0x18044C): copies the 8 bytes entry N of the table at +8 gives the offset of into its second argument
 * and returns 1, or returns 0 when there is no table, N is past its count or the offset is 0. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk18044CEntry {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 offset;
} Unk18044CEntry;

typedef struct Unk18044CTable {
    /* 0x0 */ u32 count;
    /* 0x4 */ Unk18044CEntry entries[1];
} Unk18044CTable;

typedef struct Unk18044CValue {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
} Unk18044CValue;

typedef struct Unk18044C {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ Unk18044CTable* table;
} Unk18044C;

extern "C" {

bool FUN_0018044c(Unk18044C* self, Unk18044CValue* out, u32 index) {
    Unk18044CTable* table = self->table;
    Unk18044CValue* value;

    if (table != NULL) {
        if (table->count > index) {
            value = (Unk18044CValue*)((u8*)table + table->entries[index].offset);
            if (value != NULL) {
                *out = *value;
                return true;
            }
        }
        return false;
    }
    return false;
}
}
