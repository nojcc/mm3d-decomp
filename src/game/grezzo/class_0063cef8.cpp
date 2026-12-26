/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63CEF8. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063cef8.h"

Unk63CEF8::~Unk63CEF8() {
}

// 0x603958
extern "C" void FUN_00603958(Unk63CEF8* self) {
    self->UpdateEdges();
}
