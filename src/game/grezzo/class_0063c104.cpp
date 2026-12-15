/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C104. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c104.h"

Unk63C104::~Unk63C104() {
    u32 i;

    for (i = 0; i < 3; i++) {
        if (unk_04[i] != NULL) {
            FUN_001de154(unk_04[i]);
            unk_04[i] = NULL;
        }
    }
}
