/* armcc 5.04 b82 matched TU. */
/* FUN_00231fc8 (0x231FC8): ORs flags into the player's byte at +0x12AED (the cutscene manager passes 8);
 * FUN_0059c0c0 (0x59C0C0) clears them (callers 0x3708F0, 0x380DF0, 0x551264). Written from the game's code: no
 * zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" void FUN_00231fc8(Player* player, s32 flags) {
    player->unk_12AED |= flags;
}

extern "C" void FUN_0059c0c0(Player* player, s32 flags) {
    player->unk_12AED &= ~flags;
}
