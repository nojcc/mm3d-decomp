/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C0E0. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The key function is not defined here, so this file does not emit
 * the vtable. */
#include "grezzo/class_0063c0e0.h"

void Unk63C0E0::vfunc_0C(void* arg) {
    Unk63C0E0_Four tmp = D_00621314;

    FUN_005fcfac(this, arg, unk_04, texture, &tmp, unk_10);
    FUN_005fcfac(this, arg, unk_08, texture, &tmp, unk_10);
}

void Unk63C0E0::vfunc_10() {
    unk_08->color.a += unk_20;
    if (unk_08->color.a <= 0.0f) {
        unk_08->color.a = 0.0f;
        unk_20 = 1.0f / 30.0f;
    } else if (unk_08->color.a >= 1.0f) {
        unk_08->color.a = 1.0f;
        unk_20 = -(1.0f / 30.0f);
    }
}

void Unk63C0E0::vfunc_14() {
    unk_04->x = 160.0f;
    unk_08->x = 160.0f;
}

void Unk63C0E0::vfunc_18() {
    unk_04->x = 32.0f;
    unk_08->x = 32.0f;
}
