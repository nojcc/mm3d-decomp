/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C3F0. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c3f0.h"
#include "grezzo/layout_names.h"

Unk63C3F0::Unk63C3F0() {
}

Unk63C3F0::~Unk63C3F0() {
}

// The names are externs because the game keeps them in another order than the table (include/grezzo/layout_names.h).
void Unk63C3F0::vfunc_1C(void* arg) {
    u32 i;

    Unk63C814::vfunc_1C(arg);
    player = UiLayout_FindPlayer(this, "main");
    const char* names[] = { D_006404F8, D_00640508, D_0064051C, D_00640538, D_006404E4 };
    for (i = 0; i < 5; i++) {
        anims[i] = UiLayout_FindAnim(this, names[i]);
    }
}
