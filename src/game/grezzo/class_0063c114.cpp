/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C114. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file
 * emits the vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c114.h"

Unk63C114::~Unk63C114() {
}

void Unk63C114::vfunc_08() {
    for (s32 i = 0; i < 8; i++) {
        if (items[i] != NULL) {
            items[i]->vfunc_08();
        }
    }
}
