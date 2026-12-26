/* armcc 5.04 b82 matched TU. */
/* FUN_005f4b30 (0x5F4B30): stores its argument at +0x184 of each of the three objects at +0x194. Written from the
 * game's code. */
#include "grezzo/ui_layouts.h"

extern "C" {

void FUN_005f4b30(UiTimeLayout* self, u32 value) {
    self->unk_194[0]->unk_184 = value;
    self->unk_194[1]->unk_184 = value;
    self->unk_194[2]->unk_184 = value;
}
}
