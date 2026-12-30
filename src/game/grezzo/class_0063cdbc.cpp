/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63CDBC. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063cdbc.h"

Unk63CDBC::Unk63CDBC() {
}

Unk63CDBC::~Unk63CDBC() {
}

void Unk63CDBC::vfunc_1C(void* arg) {
    s32 i;

    Unk63C814::vfunc_1C(arg);
    icons = (Unk63CC30*)FUN_001598a0(this, "item_icon_l", 0);
    for (i = 0; i < 4; i++) {
        panes[i] = &icons->root;
    }
    enabled = true;
    for (i = 0; i < 4; i++) {
        FUN_00600c78(i, "item_icon_pane");
        FUN_0060101c(i, "item_icon_pane");
    }
    vfunc_28(current);
}

#ifdef NON_MATCHING
// The game keeps this in r5 and index in r4; armcc swaps them.
void Unk63CDBC::vfunc_28(s32 index) {
    if (icons->FUN_00601c70(index)) {
        current = index;
    }
}
#endif

void Unk63CDBC::vfunc_2C(s32 index) {
    if (icons->FUN_00601c70(index)) {
        if (index == 4) {
            current = 3;
        } else if (index == 5) {
            current = 2;
        } else {
            current = index;
        }
    }
}
