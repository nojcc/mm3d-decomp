/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63CCAC. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063ccac.h"

Unk63CCAC::Unk63CCAC() {
    s32 i;

    for (i = 0; i < 14; i++) {
        widgets[i] = NULL;
    }
}

Unk63CCAC::~Unk63CCAC() {
}
