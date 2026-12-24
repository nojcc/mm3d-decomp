/* armcc 5.04 b82 matched TU. */
/* Unk63BBB4's slots 7, 8, 9 and 12 (include/grezzo/class_0063bbb4.h), which armlink placed apart from its other slots.
 * No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063bbb4.h"

s32 Unk63BBB4::vfunc_20() {
    return jointCount;
}

s8 Unk63BBB4::FUN_006106fc(s32 index) {
    if (index >= jointCount) {
        return false;
    }
    return jointShown[index];
}

Unk63BBB4Resource* Unk63BBB4::vfunc_24() {
    return res;
}

Unk63BCE4Owner* Unk63BBB4::vfunc_30() {
    return unk_04;
}
