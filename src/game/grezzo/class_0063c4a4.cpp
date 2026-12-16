/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C4A4. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c4a4.h"

void Unk63C4A4::vfunc_28(s32 index, s32 arg) {
    s32 a = 0;
    s32 c;

    if (index == 3) {
        a = -1;
        c = 0;
    } else {
        c = 0;
        if (index == 5) {
            c = 1;
        }
    }
    UiWidget_SetMessage(this, slots[index], arg, 9, a, 1, c);
}

void Unk63C4A4::vfunc_20() {
}

void Unk63C4A4::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C4A4::~Unk63C4A4() {
    vfunc_0C();
}
