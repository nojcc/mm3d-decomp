/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C198. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). The constructor assigns in its body:
 * the game clears 0x19C (0x5F30F4) after 0x1A0 to 0x1AC, not in declaration order. */
#include "grezzo/class_0063c198.h"

Unk63C198::Unk63C198() : widgets() {
    chatAlert = NULL;
    eventTimer = NULL;
    aActionIcon = NULL;
    bActionIcon = NULL;
    unk_19C = 0;
    countdownLayout = NULL;
    countdownArchiveId = 0xFFFF;
    perfectLayout = NULL;
    perfectArchiveId = 0xFFFF;
}

Unk63C198::~Unk63C198() {
}
