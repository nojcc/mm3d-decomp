/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C470. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c470.h"

void Unk63C470::vfunc_28(s32 arg) {
    UiWidget_SetMessage(this, widget, arg, 0, 1, 0, 0);
}

void Unk63C470::vfunc_20() {
}

void Unk63C470::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C470::~Unk63C470() {
    vfunc_0C();
}

extern "C" {

Vec3f* FUN_005f7dc8(Unk63C470* self, u8 song) {
    return &self->songPositions[song]->place.translate;
}

bool FUN_005f7e84(Unk63C470* self, u8 song) {
    return self->songWidgets[song]->place.alpha > 0.0f;
}
}
