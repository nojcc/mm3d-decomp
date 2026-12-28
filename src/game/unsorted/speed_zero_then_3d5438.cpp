/* armcc 5.04 b82 matched TU. */
/* FUN_004a50b4 (0x4A50B4): clears the speed and sets the function at +0x348 to 0x3D5438. Written from the game's code.
 */
#include "game/actors/En_Skb/z_en_skb.h"

extern "C" {

void FUN_004a50b4(EnSkb* self) {
    self->actor.speed = 0.0f;
    self->actionFunc = FUN_003d5438;
}
}
