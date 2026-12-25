/* armcc 5.04 b82 matched TU. */
/* FUN_001d0f1c (0x1D0F1C): unlinks an entry from the list at +0x1DC. Written from the game's code; no assert string
 * names the file. */
#include "grezzo/class_0063b564.h"

extern "C" {

void FUN_001d0f1c(Unk1B5C30* self, Unk1D0F1C* entry) {
    self->unk_1DC.Remove(&entry->node);
}
}
