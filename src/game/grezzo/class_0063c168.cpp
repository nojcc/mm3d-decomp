/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C168. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c168.h"

Unk63C168::Unk63C168() {
    for (s32 i = 0; i < 5; i++) {
        widgets[i] = NULL;
    }
    unk_1E0 = NULL;
    unk_1E4 = NULL;
    for (s32 i = 0; i < 5; i++) {
        unk_2D8[i] = 0;
    }
}

// Its own slot 3 (0x5FD854) only calls the base's slot 3, and armlink turned that tail call into a NOP because the
// base's function comes next; the destructor calls the base's directly.
Unk63C168::~Unk63C168() {
    Unk63C814::vfunc_0C();
}

void Unk63C168::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

void Unk63C168::vfunc_20() {
}
