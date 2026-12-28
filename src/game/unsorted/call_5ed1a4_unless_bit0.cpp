/* armcc 5.04 b82 matched TU. */
/* FUN_00609e30 (0x609E30): calls FUN_005ed1a4 with the word at +0x164 and 0x30000 and sets the byte at +0x184 to 1,
 * unless its bit 0 is set. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00609e30(PlayUnk100* self) {
    if (!(self->unk_184 & 1)) {
        FUN_005ed1a4((struct Unk5ED1A4*)self->unk_164, 0x30000);
        self->unk_184 = 1;
    }
}
}
