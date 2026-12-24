/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63D224 (include/grezzo/class_0063d224.h): slots 0 and 1, how many elements its list has and one
 * of them, and three of the methods the text parser calls, each with a copy for the second base. The destructor is not
 * defined here, so this file does not emit the vtable. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063d224.h"

s32 Unk63D224::vfunc_00() {
    return count;
}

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

void Unk63D224::vfunc_10C() {
    unk_44 = true;
}
