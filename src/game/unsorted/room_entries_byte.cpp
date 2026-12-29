/* armcc 5.04 b82 matched TU. */
/* FUN_001f5998 (Grezzo's; DmHina calls it with 0 where mm clears roomCtx.curRoom.segment, and so does
 * Cutscene_ProcessCommands): stores a byte at +0xD0 of each object the room context's 0x44-byte entries at +0x18 point
 * to, for the count at +0x7. Takes the room context as void* (include/functions.h). Written from the game's code. */
#include "global.h"
#include "unk_1f5998.h"

extern "C" void FUN_001f5998(void* roomCtx, u8 value) {
    Unk1F5998* self = (Unk1F5998*)roomCtx;
    s32 i;

    for (i = 0; i < self->count; i++) {
        Unk1F5998Target* target = self->entries[i].target; // NULL for an entry with no object

        if (target != NULL) {
            target->unk_D0 = value;
        }
    }
}
