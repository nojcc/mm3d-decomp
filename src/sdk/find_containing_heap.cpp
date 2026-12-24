/* RVCT 4.1 b1049 matched TU. */
/* FUN_001623c4 (0x1623C4): finds the smallest entry whose range holds the address. No assert string names the
 * file, so the name is a placeholder. Written from the game's code. */
#include "unk_151d04.h"

typedef struct Unk1623C4 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ Unk151D04List children;
    /* 0x18 */ u32 start;
    /* 0x1C */ u32 end;
} Unk1623C4;

extern "C" {

Unk1623C4* FUN_001623c4(Unk151D04List* list, u32 address) {
    Unk1623C4* entry = NULL;

    while ((entry = (Unk1623C4*)FUN_00151d04(list, entry)) != NULL) {
        if (entry->start <= address && address < entry->end) {
            Unk1623C4* child = FUN_001623c4(&entry->children, address);

            return child != NULL ? child : entry;
        }
    }
    return NULL;
}
}
