/* FUN_0016a388 (0x16A388): the word at +8 of the first of three 12-byte entries from +0x14 whose type is 0x2000; with
 * none, the game reads through NULL. 0x16A348, 0x1804E0, 0x60C1C4 and 0x60C23C are the same for other types and
 * fields. Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "unk_16a348.h"

extern "C" u32 FUN_0016a388(Unk16A348<3>* self) {
    Unk16A348Entry* entry;

    if (self->entries[0].type == 0x2000) {
        entry = &self->entries[0];
    } else if (self->entries[1].type == 0x2000) {
        entry = &self->entries[1];
    } else if (self->entries[2].type == 0x2000) {
        entry = &self->entries[2];
    } else {
        entry = NULL;
    }
    return entry->unk_8;
}
