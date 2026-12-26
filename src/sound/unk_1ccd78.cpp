/* RVCT 4.1 b1049 matched TU. */
/* FUN_001ccd78 (0x1CCD78): puts an entry last in the list of what wants to know that memory goes away. Written from the
 * game's code. */
#include "sound/unk_1b5c30.h"

extern "C" void FUN_001ccd78(Unk1CCD24* self, Unk63B58C* entry) {
    self->PushBack(entry);
}
