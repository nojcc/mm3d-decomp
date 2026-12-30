/* armcc 5.04 b82 matched TU. */
/* Grezzo's classes at vtables 0x63C6A4 and 0x63C6D8. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The second derives from the first, and its constructor (0x5FB1C4)
 * has the first's (0x5FA500) inlined, so the two are in one file. Both destructors are defined here, so this file
 * emits the vtables; --vfe removed the deleting destructors and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c6d8.h"

Unk63C6A4::~Unk63C6A4() {
}

Unk63C6A4::Unk63C6A4() : widgets(), players(), unk_190(10), unk_192(0) {
}

Unk63C6D8::Unk63C6D8() : icon(NULL), iconLayout(NULL) {
}

Unk63C6D8::~Unk63C6D8() {
}
