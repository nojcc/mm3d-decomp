/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d416c (0x5D416C; include/sound/player.h): clears a sound player's settings. The function before it,
 * Unk5D4138::FUN_005d4138, ends by calling it, which the linker makes a fall-through. Written from the game's code. */
#include "sound/player.h"

void FUN_005d416c(Unk193F34* player, Unk5D4138* settings) {
    player->unk_10 = NULL;
}
