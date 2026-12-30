/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C1F8. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c1f8.h"

Unk63C1F8::Unk63C1F8() {
}

void Unk63C1F8::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C1F8::~Unk63C1F8() {
    vfunc_0C();
}

void Unk63C1F8::vfunc_20() {
}

void Unk63C1F8::vfunc_1C(void* arg) {
    u32 i;

    Unk63C814::vfunc_1C(arg);
    player = UiLayout_FindPlayer(this, "main");
    for (i = 0; i < 2; i++) {
        anims[i] = UiLayout_FindAnim(this, D_0065655C[i]);
    }
}
