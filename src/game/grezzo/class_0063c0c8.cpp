/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C0C8. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063c0c8.h"

void Unk63C0C8::vfunc_24(void* arg) {
    Unk63C0C8_Four tmp = D_00621314;

    FUN_005fcfac(this, arg, unk_04, unk_0C, &tmp, unk_10);
    FUN_005fcfac(this, arg, unk_08, unk_0C, &tmp, unk_10);
}

#ifdef NON_MATCHING
// 3 words off: armcc keeps unk_08+0x38 in a register. The game reloads the pointer at +8 and
// stores through [r1, #0x38]. The constants (0, 1/30, 1, -1/30) match.
void Unk63C0C8::vfunc_28() {
    f32* slot = (f32*)((char*)unk_08 + 0x38);
    f32 value = *slot + unk_20;

    *slot = value;
    if (value <= 0.0f) {
        *slot = 0.0f;
        unk_20 = 1.0f / 30.0f;
        return;
    }
    if (value < 1.0f) {
        return;
    }
    *slot = 1.0f;
    unk_20 = -(1.0f / 30.0f);
}
#endif

void Unk63C0C8::vfunc_2C() {
    *unk_04 = 160.0f;
    *unk_08 = 160.0f;
}

void Unk63C0C8::vfunc_30() {
    *unk_04 = 32.0f;
    *unk_08 = 32.0f;
}
