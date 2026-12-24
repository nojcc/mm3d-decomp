/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C2F0. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 11 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c2f0.h"

void Unk63C2F0::vfunc_28(s32 index, s32 arg) {
    UiWidget_SetMessage(this, slots[index], arg, 0, 1, 0, 0);
}

void Unk63C2F0::vfunc_20() {
}

void Unk63C2F0::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C2F0::Unk63C2F0() {
    slots[0] = NULL;
    slots[1] = NULL;
}

Unk63C2F0::~Unk63C2F0() {
    vfunc_0C();
}
