/* RVCT 4.1 b1049 matched TU. */
/* FUN_001641a8 (0x1641A8): keeps an EXIF directory entry that a table of wanted tags lists. It returns false on a type
 * that differs from the table's or a tag already kept. An empty value is left out, as is a type 2 value that doesn't
 * end in 0 and a type 5 or 10 value with an 8-byte element whose last four bytes are 0. 0x1526C0 and 0x152D3C call
 * it for each entry FUN_00164c90 has read (0x15280C, 0x152EEC). Those four bytes are tested with | in the game too
 * (0x164264 to 0x16426C). Written from the game's code. */
#include "global.h"

// A directory entry as FUN_00164c90 reads it.
typedef struct Unk164C90Entry {
    /* 0x0 */ u32 size; // of the value, in bytes
    /* 0x4 */ const u8* data;
    /* 0x8 */ u16 tag;
    /* 0xA */ u8 type;
    /* 0xB */ u8 found; // set once an entry is kept
} Unk164C90Entry;

// A wanted tag: the entry it is kept in and the type it must have.
typedef struct Unk1641A8Tag {
    /* 0x0 */ u8 index;
    /* 0x1 */ u8 type;
    /* 0x2 */ u16 tag;
} Unk1641A8Tag;

extern "C" {

bool FUN_001641a8(Unk164C90Entry* entries, const Unk164C90Entry* entry, const Unk1641A8Tag* tags, u32 count) {
    u32 i;

    for (; count != 0; count--, tags++) {
        if (tags->tag == entry->tag) {
            if (tags->type != entry->type || entries[tags->index].found) {
                return false;
            }
            if (entry->size == 0) {
                return true;
            }

            switch (entry->type) {
                case 2:
                    if (entry->data[entry->size - 1] != 0) {
                        return true;
                    }
                    break;
                case 5:
                case 10:
                    for (i = 0; i < entry->size; i += 8) {
                        if ((entry->data[i + 4] | entry->data[i + 5] | entry->data[i + 6] | entry->data[i + 7]) == 0) {
                            return true;
                        }
                    }
                    break;
            }

            entries[tags->index] = *entry;
            entries[tags->index].found = true;
            break;
        }
    }
    return true;
}
}
