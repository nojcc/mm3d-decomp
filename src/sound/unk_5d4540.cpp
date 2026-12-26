/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d4540 (0x5D4540): copies the word at +0xC to +0x14. Written from the game's code. */
#include "sound/unk_63b344.h"

extern "C" {

void FUN_005d4540(Unk5D1114Entry* entry) {
    entry->unk_14 = entry->unk_0C;
}
}
