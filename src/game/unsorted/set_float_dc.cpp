/* armcc 5.04 b82 matched TU. */
/* FUN_001313d0 (0x1313D0): sets one of a sound player's floats at +0xDC. Written from the game's code. */
#include "global.h"
#include "sound/player.h"

extern "C" {

void FUN_001313d0(Unk193F34* self, s32 index, f32 value) {
    self->unk_DC[index] = value;
}
}
