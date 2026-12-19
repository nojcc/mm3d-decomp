/* armcc 5.04 b82 matched TU. */
/* The memory streams at vtables 0x63B1DC and 0x63B1C8 (include/grezzo/class_0063b1dc.h). No assert string names the
 * file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. No key function is defined
 * here, so this file emits neither vtable. Unk63B1C8::Read (0x5D1D8C) is 4 words off and calls __aeabi_memcpy, which
 * symbols/functions.csv does not name yet (FUN_0030009c), so it is not kept here as context. */
#include "grezzo/class_0063b1dc.h"

void Unk63B1DC::Seek(s32 offset, s32 origin) {
    switch (origin) {
        case 0:
            pos = offset;
            break;
        case 1:
            pos += offset;
            break;
        case 2:
            pos = size - offset;
            break;
    }
}
