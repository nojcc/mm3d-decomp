/* RVCT 4.1 b1049 matched TU. */
/* The items of the classes at vtables 0x63B344 and 0x63B35C (include/sound/unk_63b344.h). In their own unit
 * because the game calls them out of line from unk_63b344.cpp. No assert string names the file. No zeldaret
 * counterpart. */
#include "sound/unk_63b344.h"

bool Unk63B344Item::FUN_005d84c0() {
    if (FUN_001517c0(unk_0C)) {
        return false;
    }
    return true;
}

void Unk63B344Item::FUN_005d84dc() {
    if (unk_3C != NULL) {
        FUN_005d1114(unk_24, unk_3C);
    }
}

bool Unk63B35CItem::FUN_005d9ad0() {
    if (FUN_001517c0(unk_0C)) {
        return false;
    }
    return true;
}

void Unk63B35CItem::FUN_005d9aec() {
    if (unk_78 != NULL) {
        FUN_005d1114(unk_24, unk_78);
    }
}
