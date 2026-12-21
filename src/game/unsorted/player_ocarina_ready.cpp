/* armcc 5.04 b82 matched TU. */
/* FUN_001e0eb0: 0 when the actor is in the player category, bit 3 of the byte Player.unk_129D0 points at is set and
 * the Ocarina of Time is owned, else -1; called from 0x1DAF94 and 0x1EBCEC. Written from the game's code; no assert
 * string names the file. */
#include "global.h"

extern "C" s32 FUN_001e0eb0(Player* self) {
    if (self->actor.category == ACTORCAT_PLAYER && (*self->unk_129D0 & 8) &&
        INV_CONTENT(ITEM_OCARINA) == ITEM_OCARINA) {
        return 0;
    }
    return -1;
}
