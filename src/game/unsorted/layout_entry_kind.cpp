/* armcc 5.04 b82 matched TU. */
/* FUN_00169e74 (0x169E74): the kind of an entry of the layout class at 0x63AB30 (Unk63AB30Entry,
 * include/grezzo/class_0063ab30.h), by which of its fields is set: 0 for +0x14, 1 for the child at +0x20 (UiLayout's
 * test in ui_layout.cpp), 2 for a halfword at +0x24 other than 0xFFFF, 3 for +0x28, else 0. Eight places call it.
 * Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a
 * placeholder. */
#include "grezzo/class_0063ab30.h"

extern "C" {

s32 FUN_00169e74(Unk63AB30Entry* entry) {
    if (entry->unk_14 != NULL) {
        return 0;
    }
    if (entry->child != NULL) {
        return 1;
    }
    if (entry->unk_24 != 0xFFFF) {
        return 2;
    }
    if (entry->unk_28 != NULL) {
        return 3;
    }
    return 0;
}
}
