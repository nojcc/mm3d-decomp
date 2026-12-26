/* armcc 5.04 b82 matched TU. */
/* FUN_001c667c (0x1C667C): a player's animation's frame count as a float, or 0 without one. Written from the game's
 * code. */
#include "global.h"

extern "C" {

f32 FUN_001c667c(UiAnimPlayer* player) {
    return (player->anim == NULL) ? 0.0f : (f32)((UiAnim*)player->anim)->frameCount;
}
}
