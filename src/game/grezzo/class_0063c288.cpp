/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C288. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c288.h"

Unk63C288::Unk63C288() {
    ready = false;
    players[0] = NULL;
    players[1] = NULL;
}

Unk63C288::~Unk63C288() {
}
