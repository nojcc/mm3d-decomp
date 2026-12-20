/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63D224 (include/grezzo/class_0063d224.h): slot 1, an entry of its list, and slots 4 and 5. Slot
 * 0 is not defined here, so this file does not emit the vtable. No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063d224.h"

void* Unk63D224::vfunc_04(s32 index) {
    return list[index];
}

void Unk63D224::vfunc_10(s32 arg) {
    unk_30 = arg;
    unk_40 = 11;
}

void Unk63D224::vfunc_14(s32 arg) {
    unk_44 = (unk_44 | arg) != 0;
    unk_30 = 0;
}
