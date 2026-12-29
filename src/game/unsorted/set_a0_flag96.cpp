/* FUN_00193dd4 (0x193DD4): stores a value at +0xA0 of a sound player and whether it is positive at +0x96 (0x193CE4 and
 * 0x1C030C call it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "sound/player.h"

extern "C" void FUN_00193dd4(Unk193F34* self, s32 value) {
    self->unk_A0 = value;
    self->unk_96 = value > 0;
}
