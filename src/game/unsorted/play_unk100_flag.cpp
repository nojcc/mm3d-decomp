/* armcc 5.04 b82 matched TU. */
/* FUN_001bafcc (0x1BAFCC): sets or clears bit 1 of the byte at +0x184 of PlayState's unk_0100 object
 * (Cutscene_ProcessCommands calls it twice). Written from the game's code: no zeldaret counterpart. No assert string
 * names the file, so the name is a placeholder. */
#include "global.h"

extern "C" void FUN_001bafcc(PlayUnk100* self, s32 set) {
    if (set) {
        self->unk_184 |= 2;
    } else {
        self->unk_184 &= ~2;
    }
}
