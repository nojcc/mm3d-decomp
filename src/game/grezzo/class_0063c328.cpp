/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C328. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c328.h"

void Unk63C328::FUN_005f50d4(s32 arg) {
    UiWidget_SetMessage(this, widget, arg, 0, 1, 0, 0);
}

void Unk63C328::vfunc_20() {
}

void Unk63C328::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C328::~Unk63C328() {
    vfunc_0C();
}
